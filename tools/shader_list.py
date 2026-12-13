#!/usr/bin/env python3
"""Merge the shaders in one or more shader_cache.bin files into port/assets/xg2_shaders.txt.

The PC port compiles every shader on that list before the game starts (port/src/shaderprep.cpp), so none is compiled
during play. A shader_cache.bin (in cache/ beside the game's settings; beside them before 12-12) holds every shader
that session compiled; play the parts of the game not covered yet (tracks, weather, split-screen, weapons), then run:

    py tools/shader_list.py port/run/cache/shader_cache.bin

The list holds only the renderer's shader ids (combiner and option bits), no game data.
"""
import struct
import sys
from pathlib import Path

LIST = Path(__file__).resolve().parent.parent / 'port' / 'assets' / 'xg2_shaders.txt'
MAGIC = 0x31534758  # "XGS1"


def read_cache(path):
    ids = set()
    data = Path(path).read_bytes()
    if len(data) < 4 or struct.unpack_from('<I', data, 0)[0] != MAGIC:
        raise SystemExit('%s: not a shader cache' % path)
    at = 4
    head = struct.Struct('<QQQ2sIII')
    while at + head.size <= len(data):
        _, id0, id1, _, _, vl, pl = head.unpack_from(data, at)
        at += head.size + vl + pl
        if at > len(data):
            break
        ids.add((id0, id1))
    return ids


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    ids = set()
    if LIST.exists():
        for line in LIST.read_text().splitlines():
            p = line.split()
            if len(p) == 2 and not line.startswith('#'):
                ids.add((int(p[0], 16), int(p[1], 16)))
    before = len(ids)
    for path in sys.argv[1:]:
        ids |= read_cache(path)
    LIST.parent.mkdir(parents=True, exist_ok=True)
    with LIST.open('w', newline='\n') as f:
        f.write('# Extreme-G 2 PC port: the renderer\'s shaders, compiled before the game starts (tools/shader_list.py)\n')
        for id0, id1 in sorted(ids):
            f.write('%016X %016X\n' % (id0, id1))
    print('%s: %d shaders (%d new)' % (LIST, len(ids), len(ids) - before))


if __name__ == '__main__':
    main()
