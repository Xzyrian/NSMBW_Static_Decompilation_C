# SDL2

Controllers (docs/CONTROLLERS.md) use SDL 2's official, unmodified 64-bit `SDL2.dll`. It is not in
this repository: `tools/fetch_sdl.py` (run by build.py) downloads it from SDL's release page, checks
its SHA-256 and puts it in `out/sdl/`; build.py copies it beside nsmbw.exe together with the licence
here (zlib; `SDL2-LICENSE.txt`). The game loads it when it starts; nothing is linked against it, and
without it the game runs without controllers.
