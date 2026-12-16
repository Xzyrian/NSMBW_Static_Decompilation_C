#!/usr/bin/env python3
"""SDL2.dll for the controllers (runtime/rt_pads.c, docs/CONTROLLERS.md): downloaded once from SDL's
own release on GitHub into out/sdl/, never committed. The zip and the DLL must have the checksums
below; anything else is refused. build.py runs this when it deploys and copies the DLL beside
nsmbw.exe. By hand: python tools/fetch_sdl.py. A newer SDL 2: change VERSION and both checksums,
and third_party/SDL2/LICENSE.txt if it changed.
"""
import hashlib, io, os, sys, urllib.request, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VERSION = '2.32.10'
URL = 'https://github.com/libsdl-org/SDL/releases/download/release-%s/SDL2-%s-win32-x64.zip' % (VERSION, VERSION)
ZIP_SHA256 = '6cf9706eefd0a4a06dc764007934d428afaf029fabdd408a9e646048c91e18fb'
DLL_SHA256 = 'b37740a72a7a9706216df9f0134894bb7a850b356fd149398c67d874cbcfacb4'
DLL = os.path.join(ROOT, 'out', 'sdl', 'SDL2.dll')
TIMEOUT_S = 30


def sha256(data): return hashlib.sha256(data).hexdigest()


def fetch():
    """the path of the checked SDL2.dll; raises OSError / ValueError when it can't be had"""
    if os.path.exists(DLL):
        with open(DLL, 'rb') as f:
            if sha256(f.read()) == DLL_SHA256: return DLL
    with urllib.request.urlopen(URL, timeout=TIMEOUT_S) as r: data = r.read()
    if sha256(data) != ZIP_SHA256: raise ValueError('%s is not the file expected (checksum)' % URL)
    dll = zipfile.ZipFile(io.BytesIO(data)).read('SDL2.dll')
    if sha256(dll) != DLL_SHA256: raise ValueError('SDL2.dll in the zip is not the one expected (checksum)')
    os.makedirs(os.path.dirname(DLL), exist_ok=True)
    with open(DLL, 'wb') as f: f.write(dll)
    return DLL


if __name__ == '__main__':
    try: print(fetch())
    except (OSError, ValueError) as e: sys.exit('SDL2.dll: %s' % e)
