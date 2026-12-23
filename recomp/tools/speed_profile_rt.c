/* speed_profile_rt.c - for a build that records a speed profile (tools/speed_profile.py): what clang's
 * own runtime library would do, which zig doesn't have. At the end of the program the three sections
 * of -fprofile-instr-generate go to the file PROFILE_OUT names, as they are in memory. Linux. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int __llvm_profile_runtime;
#define SECTION(s) extern char __start___llvm_prf_##s[], __stop___llvm_prf_##s[]
SECTION(data); SECTION(cnts); SECTION(names);
#define SIZE(s) ((uint64_t)(__stop___llvm_prf_##s - __start___llvm_prf_##s))
__attribute__((destructor)) static void write_counts(void) {
    const char *p = getenv("PROFILE_OUT"); FILE *f = p ? fopen(p, "wb") : NULL; if (!f) return;
    uint64_t h[6] = {(uint64_t)__start___llvm_prf_data, SIZE(data), (uint64_t)__start___llvm_prf_cnts, SIZE(cnts), 0, SIZE(names)};
    fwrite(h, sizeof h, 1, f);
    fwrite(__start___llvm_prf_data, 1, SIZE(data), f); fwrite(__start___llvm_prf_cnts, 1, SIZE(cnts), f); fwrite(__start___llvm_prf_names, 1, SIZE(names), f);
    fclose(f);
}
