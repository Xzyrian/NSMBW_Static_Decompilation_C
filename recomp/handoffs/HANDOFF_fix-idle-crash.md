# HANDOFF fix/idle-crash - the crash after ~108 minutes idle in 3-22 (0.1.101)

**Result: no software cause. The crash is a hardware fault on the user's machine** (one wrong bit
in a memory address the CPU computed). The game's code and its guest state cannot produce the
address that faulted. The branch has no game fix: it adds a crash-report check (the code bytes
at the crash, compared with the exe file, and the registers) so that the next report of this
kind can be settled from the log alone.

## The crash report

`nsmbw_log.txt` (6,689 lines), at its end:

    *** CRASH: exception C0000005 at 00000001433744CE (image+0x33744CE) reading address 0000000185009BA8
    native stack (image offsets): 33744CE 743C8C 33F6B47 69B665 69B739 32DE2C6 3321B44 3321639

The exe is the user's `game\nsmbw.exe` (PE timestamp 0x6B1C6FFA, built 2026-12-11 21:49, the same
stamp as `game\nsmbw.syms`'s header; the run started ~21:51 and crashed ~00:13, 511,781 frames).
The user's checkout is at a510baf (= the latest main_working) with `rt_plat_win.c`, `rt.h` and
`gm_s_state.c` unchanged, so the build matches a510baf.

## 1. The symbolized stack

Names from `nsmbw.syms`; every frame's function start checked against the exe's own `.pdata`
(RtlLookupFunctionEntry's table) - all agree.

| offset | function | kind |
|---|---|---|
| 33744CE | `sStateMethod_execute` + 0x5E (sStateMethod_c::executeStateMethod, 0x8015FAE0) | native, runtime/gm_s_state.c |
| 743C8C | `execute__13dRemoconMng_cFv_800DC480` + 0x1CC (dRemoconMng_c::execute) | recompiled (call through `ppc_call_indirect`) |
| 33F6B47 | `hle_fn_800E4E40` + 0x757 (dSys_c::execute) | native, runtime/gm_d_scene.c |
| 69B665 | `fn_800C9F40` + 0xA5 | recompiled (main's loop) |
| 69B739 | `fn_800C9F60` + 0xA9 | recompiled |
| 32DE2C6 | `thread_main` + 0x66 | runtime |
| 3321B44 | `fiber_entry` + 0x14 | runtime (rt_state.c) |
| 3321639 | `rt_fboot` + 0xA | runtime |

So: the frame's dSys_c::execute -> dRemoconMng_c::execute -> the remote's connect state machine
(sStateMethod_c::executeStateMethod). This runs every frame for every remote, idle or not. (The
guest side's "game thread" stack through fn_2_1B65E0 / DrawAllLayoutsAfterX is that thread's last
saved stack, not the code that was running.)

## 2. The faulting instruction - and why no pointer was bad

The bytes at image+0x33744CE in the exe (`48 8B 05 D3 56 C9 01 8B 00 ...`):

    33744C5  call gm_prologue_c_                 ; GM_FN(0x8015FAE0)
    33744CA  mov  [rsp+0x58], eax
    33744CE  mov  rax, [rip+0x1C956D3]           ; <- the crash: loads .refptr.gm_psq_last_ (image+0x5009BA8, .rdata)
    33744D5  mov  eax, [rax]                     ;    then gm_psq_last_ itself
             = `const uint32_t gm_psq_ = gm_psq_last_;` in GM_FN (gm.h)

(A fresh compile of gm_s_state.c with build.py's flags gives the same sequence: the
`IMAGE_REL_AMD64_REL32 .refptr.gm_psq_last_` load right after the `gm_prologue_c_` call.)

The instruction is a **rip-relative load**: its address is fixed by the code itself,
0x1433744D5 + 0x1C956D3 = **0x145009BA8** (a read-only `.rdata` slot holding 0x1460421A8, the
address of `gm_psq_last_` in `.data`). No register and no guest value takes part. The CPU read
**0x185009BA8** instead: the right address **plus 0x40000000 - bit 30 set**. That is the same
as the displacement's top byte read as 0x41 instead of 0x01 (one bit).

- 0x185009BA8 is not guest memory (guest RAM is fixed at 0x500000000000, rt_state.c
  RT_GUEST_VA; the log has no "can't go at its fixed address" line) and is past the image's end
  (0x1477B6000). It is nothing; there is no guest address to turn it into, and no pointer of the
  game's was wrong.
- The code can't have been changed by the program: `.text` is mapped read-only (characteristics
  0x60000020), the runtime never calls VirtualProtect / WriteProcessMemory / FlushInstructionCache
  (grep), and a stray guest write can't reach it (it would fault instead of writing).
- The same load (`.refptr.gm_psq_last_`) is at **9,233 places** in the exe - every GM_FN native's
  entry - and this one runs several times a frame; it executed correctly for 2 h 22 min before.
- The exe on disk today has the right bytes (checked above), and the profiler that was on
  (`[profile] sampler on`) only suspends the thread and reads its context (no SetThreadContext).

So the CPU either computed the address wrongly or fetched one flipped bit of the instruction from
memory (cache / RAM). Either is the hardware. The user's CPU (seen from the Linux VM on that
machine) is a **13th Gen Intel Core i5-13600K** - a Raptor Lake part, the family with the known
instability (Intel's "Vmin shift" microcode updates 0x129 / 0x12B / 0x12F), whose typical symptom
is exactly this: rare, unrepeatable access violations in long-running games. Not proven here (the
microcode version isn't visible from the VM), but it fits.

## 3. Root cause

**None in the code** - no function, file, commit or hle_funcs row introduced it. Not
dRemoconMng_c, not the runtime's remote handling ([wm]), not the pause menu, and not a stage-6
native: the faulting instruction is the generic GM_FN prologue code that every native shares; the
guest state at that moment cannot change the address it reads.

The idle and the remote's disconnect / reconnect were coincidence: the remote manager's state
machine runs every frame anyway (the stack shows the per-frame dSys_c::execute path, not a
connect event), eleven disconnect / reconnect cycles before it went through cleanly (one at frame
~97,600 in an earlier idle in 3-21, ten in this one), and the crash came ~28,500 frames after the
last reconnect, at no event of its own. A long session is simply more time for a rare fault.

## 4. What the branch changes

`runtime/rt_plat_win.c` only (+32 lines, Windows crash report; nothing else, no native touched):
the crash report now also prints

- the registers (rax..r15) at the crash, and
- `code at the crash:` the 16 bytes at the faulting address, then `(the same as the exe file)` or
  `- DIFFERENT from the exe file: <the file's bytes>` (read from the exe through its section
  table), or why it couldn't check.

With that, a report like this one says at once whether the code in memory was intact (then: the
CPU) or changed (then: memory), and the registers show whether a computed address came from
them. It only reads; it runs only in the crash filter.

## 5. The recipe

None: a one-bit hardware error can't be reproduced by input. The directed recipe the brief
proposed (RT_WARP into 3-22 and driving the game's idle remote disconnect / reconnect) was **not
run**: no guest behaviour can change the target of a rip-relative load, so it could only be a
negative control. (It can still be built if the coordinator wants that control; it would need
the game's idle-disconnect timer forced in a small RT_TEST_ hook.) Nothing added to
tools/ab_inputs/README.md.

## 6. Verification

- Windows compile of the changed file: `python3 -m ziglang cc -target x86_64-windows-gnu
  -std=gnu11 -O2 -fno-stack-protector -march=x86_64_v3 -ffp-contract=off -Iruntime -Iout -c
  runtime/rt_plat_win.c` clean, and no warning in the new code with `-Wall -Wextra`.
- The A/B: rt_plat_win.c isn't part of the Linux build (build_linux_clang.sh / build_runtime.sh
  use rt_plat_linux.c), so the A/B binary (`nsmbw_clang`) is byte-for-byte the same as
  main_working's and s_stock_quicksave / the goal recipe / d_no_input are unchanged by
  construction; they were not rerun. The crash filter's new output wasn't exercised on Windows
  (no Windows machine here): worth one forced crash on the user's machine.
- main_working was still at a510baf when the branch was pushed (nothing to merge).

## 7. For the user (not code)

If it happens again: update the motherboard BIOS to one with Intel's 0x12B or later microcode,
leave XMP / memory overclocks and CPU overclocks / undervolts off while testing, look in Windows'
Event Viewer for WHEA-Logger errors around the crash time, and run a memory test (MemTest86)
and a CPU stress test (OCCT, y-cruncher). With this branch's report, a second crash whose code
bytes match the exe file and whose address can't come from the registers is the CPU again.

## CHANGELOG entry draft

    ## 2026-12-12 - Claude: fix/idle-crash - the 3-22 idle crash was the machine's; the crash report checks the code

    **The crash after ~108 minutes idle (0.1.101, image+0x33744CE reading 0x185009BA8) has no
    software cause.** The faulting instruction is the rip-relative load of `.refptr.gm_psq_last_`
    in sStateMethod_c::executeStateMethod's GM_FN prologue (dSys_c::execute -> dRemoconMng_c::execute
    -> the remote's state machine, every frame); its address is fixed by the code (0x145009BA8),
    and the CPU read 0x40000000 past it (bit 30) - a hardware error (the user's CPU is an
    i5-13600K, Raptor Lake). The idle and the remote's periodic disconnect / reconnect were
    coincidence. The Windows crash report now prints the registers and the code bytes at the
    crash compared with the exe file, so such a report is settled from the log.
    **Verified**: rt_plat_win.c's Windows compile clean; the Linux A/B binary is unchanged (the
    file isn't in it). HANDOFF_fix-idle-crash.md has the symbolized stack and the evidence.
