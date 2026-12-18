# HANDOFF fix/profiler-stack-bounds - the sampler crashed at start-up under Wine on an Android device

**Result: the sampling profiler again (only on with `profile = 1`), a different trigger from
fix/profiler-crash.** On a phone running the Windows build under Wine with an x86 emulator, the
sampler unwound the game thread from registers that weren't a real stack frame and read address
0x8D0. Fix: before every unwind step the sampler checks that the stack pointer - and the frame
register, where the function's body uses one - is inside the thread's stack; if not, it keeps what
it has and stops there.

## The crash report

From another device (0.1.102, the build of 1d2da74: `prof_main` lands at 0x58A3C01 in that exe):

    [gl] OpenGL renderer: zink (Turnip Adreno (TM) 710) | 4.6 (Core Profile) Mesa 22.2.5
    *** CRASH: exception C0000005 at 00000002881B7946 (image+0x1481B7946) reading address 00000000000008D0
    registers: rax 8D0 ... rcx 60 ... r14 8E5FA30 ...
    code at the crash: F3 0F 6F 00 41 0F 11 84 0E A0 01 00 00 ... (outside the exe)
    native stack (image offsets): 1481B7946 1481B762B 58A3C01 148124949 14818FDB3
    cpu: fiber 0000000000000000 ...

- zink on Turnip / Adreno 710 + Mesa: an Android device running Windows x64 code under Wine and
  an x86-64 emulator (Winlator / Mobox style). Its settings.ini had `profile = 1` (the sampler
  is off by default).
- `fiber 0`, no guest threads: start-up, before __start - the game thread was still in the
  runtime's boot (GL set-up), on its own stack.
- 0x58A3C01 = `prof_main` + 0x531: the return from the call at 0x58A3BFB - the sampler's leaf
  unwind (`RtlVirtualUnwind` after `prof_at_return` said no; the vzeroupper check in the
  disassembly just before it).
- The faulting code (Wine's unwinder): `movdqu xmm0, [rax]; movups [r14+rcx+0x1A0], xmm0` -
  restoring xmm6 (rcx 0x60) into the sampler's CONTEXT (r14) from [rax] = 0x8D0. The frame it
  was unwinding sat near address 0: the stack pointer or frame pointer GetThreadContext returned
  for the suspended thread wasn't on any stack.

## Root cause

`prof_main` trusts the registers GetThreadContext gives it: it calls RtlVirtualUnwind on them,
and reads `*(rsp)` for a function with no unwind entry, with no check that they point at the
thread's stack. On Windows they always do (the earlier crash was Windows' unwinder misreading
an epilogue, fix/profiler-crash); under Wine with an x86 emulator they need not - a thread
suspended while the emulator runs its own code, or in a native (ARM) library, can come back with
an rsp / rbp that isn't one. (Not reproduced here; the registers in the report are the unwinder's,
not the suspended thread's.)

## The fix (rt_plat_win.c, sampler only)

- `prof_tib`: the game thread's TEB, taken in `prof_start` (which runs on that thread - it's the
  thread the sampler suspends). Its StackLimit .. StackBase is the stack the thread is on: the
  boot stack, then the running fiber's (rt_state.c `tib_set` keeps them on the fiber).
- `prof_can_unwind(context, image base, function entry)`: the stack pointer is inside that
  range (with 8 bytes for the read at rsp), and when the function uses a frame register
  (UNWIND_INFO FrameRegister) and rip is past its prolog, that register is inside it too. Named
  constants for the UNWIND_INFO bytes; an indirect entry (UnwindData bit 0) skips the frame
  register check.
- Called before each unwind step - the loop out of system DLLs and the leaf's caller. When it says
  no, the step isn't taken: the sample keeps its leaf with no caller (or, in a DLL, no leaf), and
  the new `prof_unwind_off` counts it; the profile's header shows it ("callers not followed: N,
  registers off the stack").
- A sample taken in the middle of a fiber switch (TEB already on the new fiber, rsp still on the
  old one) is now one of those too, instead of an unwind on the wrong stack.

This doesn't make Wine's unwinder itself safe against everything, but every address it reads now
starts from a frame inside the thread's stack.

## Verification

- Windows compile of rt_plat_win.c (the usual zig cc line) clean; no warning in the new code with
  -Wall -Wextra.
- Not part of the Linux build: the A/B binary is unchanged by construction.
- Not run under Wine / on the device (none here). On Windows, worth one profile = 1 session:
  "callers not followed" should stay near 0 there.
- Until it's merged: `profile = 0` (the default) on that device avoids it.

## CHANGELOG entry draft

    ## 2026-12-14 - Claude: fix/profiler-stack-bounds - the sampler checks it unwinds on the stack

    **With profile = 1, the build crashed at start-up under Wine with an x86 emulator** (an Android
    device: zink / Turnip): the sampler unwound the game thread from registers that weren't on its
    stack (a frame near address 0). Each unwind step now first checks the stack pointer - and the
    frame register in a function body that uses one - against the thread's stack (its TEB's
    StackLimit .. StackBase, kept on the running fiber); outside it the sample stops there and is
    counted ("callers not followed" in nsmbw_profile.txt). **Verified**: the Windows compile clean;
    the Linux A/B binary unchanged. HANDOFF_fix-profiler-stack-bounds.md.
