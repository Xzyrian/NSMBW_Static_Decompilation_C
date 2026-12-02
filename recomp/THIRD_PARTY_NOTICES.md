# Third-party code

## 8-player module (nsmbw-project, v0.6.5) - removed 2026-12-01

Builds up to 0.1.81 included the 8-player module, an open-source project for the original game
(Mozilla Public License 2.0, https://mozilla.org/MPL/2.0/; source: https://github.com/mkwcat/nsmbw-project,
tag v0.6.5). Its PowerPC build was linked and recompiled with the game, and parts of it were
ported to native C in `runtime/`.

From 0.1.82 the game is back to its own 4-player code (docs/STOCK.md): the module, its archive
and every file ported from it are gone, so builds from 0.1.82 on contain none of its code. For
the builds that did, the source address above is where its source code can be obtained.
