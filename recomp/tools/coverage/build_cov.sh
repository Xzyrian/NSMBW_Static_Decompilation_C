#!/bin/sh
# tools/coverage/build_cov.sh - a coverage build for tools/dol_scope.py --reach (HANDOFF_dol-scope.md):
# the recompiled chunks again with cov.h force-included (PPC_ENTER counts each function's entries)
# into out/objcov/, linked with the runtime objects of the last build_linux_clang.sh build, and
# with wrappers (wrap_gen.py, the linker's --wrap) that count every call into an hle_ function.
# Run build_linux_clang.sh first. Then, e.g. (the common environment of tools/ab_inputs/README.md):
#   RT_GM_VERIFY=orig RT_COVERAGE_OUT=cov_qs.txt $BUILD_TMP/nsmbw_cov . <disc>   (with s_stock_quicksave)
# RT_GM_VERIFY=orig runs the stage-6 natives' PowerPC originals (their callees count too); the
# wrappers count the calls of every hle_ function (natives, transliterations, hooks).
set -e
cd "$(dirname "$0")/../.."
ZCC="python3 -m ziglang cc -target x86_64-linux-gnu"
FLAGS="-std=gnu11 -O2 -g -w -fno-stack-protector -fcf-protection=none -Iruntime -Iout"
O=out/objcov; mkdir -p $O
for f in out/recomp_*.c; do o=$O/$(basename $f).o; [ -f "$o" ] && [ "$o" -nt "$f" ] && [ "$o" -nt tools/coverage/cov.h ] && continue; echo "$f"; done | \
  xargs -r -P "$(nproc)" -I{} sh -c "$ZCC $FLAGS -include tools/coverage/cov.h -c {} -o $O/\$(basename {}).o || { rm -f $O/\$(basename {}).o; exit 1; }"
$ZCC $FLAGS -c tools/coverage/rt_cov.c -o $O/rt_cov.o
python3 tools/coverage/wrap_gen.py $O
$ZCC $FLAGS -c $O/cov_wrap.c -o $O/cov_wrap.o
LIST=$(sed -n 's/^for f in \(rt_core .*rt_plat_linux\); do.*/\1/p' build_linux_clang.sh)
OBJS=""
for f in out/recomp_*.c; do OBJS="$OBJS $O/$(basename $f).o"; done
for f in $LIST; do OBJS="$OBJS out/objclang/$f.o"; done
BUILD_TMP=${BUILD_TMP:-/tmp/nsmbw_build}; mkdir -p "$BUILD_TMP"
$ZCC $OBJS $O/rt_cov.o $O/cov_wrap.o @$O/cov_wrap.flags -lm -lpthread -ldl -o "$BUILD_TMP/nsmbw_cov"
echo built $BUILD_TMP/nsmbw_cov
