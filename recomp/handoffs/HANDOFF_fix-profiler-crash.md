# HANDOFF fix/profiler-crash - the crash in the sampling profiler (0.1.102)

**Result: a real bug, in the sampling profiler, not in the game.** The profiler thread crashed
while unwinding the game thread's stack: Windows' unwinder misreads one instruction of clang's
epilogues (`pop rbp; vzeroupper; ret`), and at that instruction it read past the top of the
fiber's stack. It only happens with the profiler on (`profile = 1` in settings.ini, the user's
setting, or NSMBW_PROFILE). Fix: rt_plat_win.c's sampler handles that instruction itself.
(The earlier crash, HANDOFF_fix-idle-crash.md, was a different one: on the game thread, in the
exe's own code.)

## The crash report

The user's `nsmbw_log.txt` (4,988 lines, version 0.1.102 = main_working 82017b4 with the local
VERSION bump; exe PE stamp 0x6B1DB8E6 = nsmbw.syms' header), at frame ~348,300 (~1 h 37 min):

    *** CRASH: exception C0000005 at 00007FF8E4AA17C0 (image+0x7FF7A4AA17C0) reading address 000060000A000620
    registers: rax 0 rbx 1 rcx 41 rdx 60000A000620 rsi 16EEF9E0 rdi 1459D1738 rbp 225B rsp 16EEF7F0
               r8 6 r9 7FF8E4A70000 r10 144EC8EFB r11 1 r12 140000000 r13 600009FFF230 r14 16EEF928 r15 146CC928C
    code at the crash: 48 8B 02 41 8B C8 48 03 C9 48 89 84 CE A0 01 00 (outside the exe)
    native stack (image offsets): 7FF7A4AA17C0 7FF7A4AA1040 7FF7A4AA0E7B 7FF7A4951048 545FC09 7FF7A4967374 7FF7A4ABCC91

(fix/idle-crash's registers and code bytes made this one quick.)

## 1. The stack: the profiler thread

| address | what |
|---|---|
| 7FF8E4AA17C0, ..A1040, ..A0E7B | ntdll (base 0x7FF8E4A70000, in r9): RtlVirtualUnwind's internals |
| 7FF8E4951048 | kernel32's RtlVirtualUnwind export |
| 14545FC09 | **`prof_main` + 0x4B9** (rt_plat_win.c): the call at 0x545FC03, the sampler's second unwind (`if (leaf) { ... RtlVirtualUnwind ... }`, finding the leaf's caller) |
| 7FF8E4967374, 7FF8E4ABCC91 | kernel32 BaseThreadInitThunk, ntdll RtlUserThreadStart |

The faulting code `mov rax,[rdx]; ...; mov [rsi+rcx*8+0x1A0],rax` is the unwinder restoring a
saved XMM register into the CONTEXT (rsi = the sampler's CONTEXT on its own stack, +0x1A0 =
Xmm0, r8 = 6: **xmm6**). In the registers: r12 = the exe's base, r15 = 0x146CC928C = the `.pdata`
entry of **`fn_2_C2F80_native`** (exe 0x4EC6CA0-0x4EC8EFF; gm_obj_09.c's
`GM_HLE_INT (fn_2_C2F80, ...)`: daLastactorStage_c's execute, with o9_selftest inlined - a
0x1438-byte frame), rdi = its unwind info (0x1459D1738).

## 2. The bad address and where it came from

Its unwind info: push rbp .. rbx (8 pushes), alloc 0x1438, rbp = rsp + 0x80 (frame register),
xmm6 .. xmm9 saved at +0x13F0 .. +0x1420. So the unwinder read xmm6's slot at establisher +
0x13F0 = 0x60000A000620, i.e. establisher = **0x600009FFF230** (r13) and rbp = 0x600009FFF2B0.

- 0x60000A000000 is the top of fiber slot 1's stack (RT_ARENA_VA 0x600000000000 + STACKS_OFF
  64 MB + 1 x STACK_STRIDE 80 MB + THREAD_STACK 16 MB, rt_state.c); above it the arena is only
  reserved, so the read faulted.
- A 0x1480-byte frame can't start 0xDD0 below the stack's top: that rbp wasn't this function's.

The function's epilogue (exe 0x4EC8EE8):

    lea  rsp, [rbp+0x13B8]
    pop  rbx / rdi / rsi / r12 / r13 / r14 / r15
    pop  rbp
    vzeroupper            ; 0x4EC8EFB  <- the game thread was here
    ret

Windows' unwinder recognizes an epilogue only as pops followed by `ret` / `jmp`. At the
`vzeroupper` it doesn't, takes the function as still in its body and rebuilds the frame from
rbp - which `pop rbp` has just made the **caller's** rbp. So it read this function's save slots at
the caller's frame + up to 0x1438: past the stack's top here. Elsewhere such a sample gives a
wrong caller silently; it crashes only when the caller's frame is near enough to the top of
the stack (here 0xDD0 below it).

clang (`-march=x86_64_v3`, AVX) puts the vzeroupper after the pops in every frame-pointer
function: **12,257** `pop rbp; vzeroupper; ret/jmp` in this exe (and nowhere else: no
`vzeroupper; pop`). One instruction each, sampled 1,000 times a second for hours - rare, but
certain to hit eventually.

## 3. Root cause

`prof_main` (rt_plat_win.c, the sampler from the profiler commits; `RtlVirtualUnwind` on the
suspended game thread's context) trusts Windows' unwinder at every instruction, and Windows'
unwinder can't handle clang's `vzeroupper` epilogues at that one instruction. Nothing in the
game code is wrong (exceptions never happen at that instruction, so only asynchronous unwinding -
the sampler - sees it).

## 4. The fix

rt_plat_win.c, `prof_at_return()`: when the leaf's rip is at a `vzeroupper` followed by `ret`, or
by a `jmp` out of its function (a tail call), the frame is already gone and the return address is
at rsp - the sampler takes it there (as it already does for a function with no unwind entry)
instead of calling RtlVirtualUnwind. Named constants for the opcodes, no other change. The DLL
loop is left alone (Microsoft's DLLs don't end functions that way).

Checked against the exe: the new test matches all 12,257 sites, every one right after `pop rbp`;
no `vzeroupper; jmp` inside its own function (where the test would be wrong) exists.

## 5. Recipe

None that runs here: it needs Windows' unwinder and a sample landing on that one instruction
with a caller near the stack's top. The user's run hit it after ~1 h 37 min with `profile = 1`
(one observation). Nothing
added to tools/ab_inputs/README.md.

## 6. Verification

- Windows compile of rt_plat_win.c (`python3 -m ziglang cc -target x86_64-windows-gnu -std=gnu11
  -O2 -fno-stack-protector -march=x86_64_v3 -ffp-contract=off -Iruntime -Iout -c`) clean; no
  warning in the new code with `-Wall -Wextra`.
- The A/B: rt_plat_win.c isn't in the Linux build, so its binary and s_stock_quicksave / the goal
  recipe / d_no_input are unchanged by construction (not rerun).
- Not run on Windows here: worth a long session with `profile = 1` on the user's machine.
- Until then, `profile = 0` in settings.ini avoids the crash.

## CHANGELOG entry draft

    ## 2026-12-12 - Claude: fix/profiler-crash - the sampling profiler crashed the game at clang's vzeroupper epilogues

    **The 0.1.102 crash (ntdll, reading 0x60000A000620) was the sampling profiler** (`profile = 1`),
    unwinding the game thread at the `vzeroupper` of a `pop rbp; vzeroupper; ret` epilogue
    (daLastactorStage_c's execute, fn_2_C2F80): Windows' unwinder doesn't take that for an
    epilogue, rebuilds the frame from the caller's rbp and read past the top of the fiber's stack.
    clang emits that epilogue in all 12,257 frame-pointer functions. The sampler now takes the
    return address at rsp there (rt_plat_win.c prof_at_return). **Verified**: the Windows compile
    clean; the test matches all 12,257 sites and nothing else; the Linux A/B binary is unchanged.
    HANDOFF_fix-profiler-crash.md.
