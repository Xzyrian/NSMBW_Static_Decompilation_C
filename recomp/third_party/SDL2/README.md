# SDL2.dll

The controllers' library (docs/CONTROLLERS.md): SDL 2.32.10, 64-bit Windows, unmodified, from the
official release `SDL2-devel-2.32.10-mingw.tar.gz` (`x86_64-w64-mingw32/bin/SDL2.dll`) at
https://github.com/libsdl-org/SDL/releases/tag/release-2.32.10. zlib licence: LICENSE.txt.

build.py copies both files next to nsmbw.exe. The game loads the DLL when it starts
(runtime/rt_pads.c); nothing is linked against it. To update: replace the DLL and the licence with
those of a newer SDL 2 release.
