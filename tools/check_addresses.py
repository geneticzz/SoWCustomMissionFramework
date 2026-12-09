"""Every game address in the framework's sources must be findable by pattern:
each 6 or 7 digit hex literal in code (// comments left out) needs a row in
AddressPatterns.inc. A missing one means the file was not made again after
the address was added (docs/internals.md, "Addresses").
usage: check_addresses.py <src>"""
import os
import re
import sys

NOT_ADDRESSES = {0x73FD000}  # image size of the Steam build (Game.cpp)

src = sys.argv[1]
rows = {int(m, 16) for m in re.findall(r"^\{(0x[0-9A-Fa-f]+),", open(os.path.join(src, "AddressPatterns.inc")).read(), re.M)}
missing = {}
for name in sorted(os.listdir(src)):
    if not name.endswith((".cpp", ".h")):
        continue
    for number, line in enumerate(open(os.path.join(src, name), encoding="utf-8", errors="replace"), 1):
        for literal in re.findall(r"\b0x[0-9A-Fa-f]{6,7}\b", line.partition("//")[0]):
            value = int(literal, 16)
            if value not in rows and value not in NOT_ADDRESSES:
                missing.setdefault(value, "%s:%d" % (name, number))
for value, where in sorted(missing.items()):
    print("no pattern for 0x%X (%s)" % (value, where))
if missing:
    sys.exit(1)
print("address patterns: every address in the sources has a row (%d rows)" % len(rows))
