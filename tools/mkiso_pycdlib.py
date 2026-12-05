#!/usr/bin/env python3
"""Build a PS2 bootable ISO 9660 level 1 image with pycdlib.

Used by tools/make_iso.sh when xorriso/genisoimage/mkisofs are not available
(for example on Android/Termux). Requires: pip install pycdlib

Usage: mkiso_pycdlib.py <staging_dir> <output.iso> <iso9660_name>=<source_file>
"""
import sys

import pycdlib


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2

    staging, output = argv[1], argv[2]
    files = []
    for spec in argv[3:]:
        iso_name, source = spec.split("=", 1)
        files.append((iso_name, source))

    iso = pycdlib.PyCdlib()
    iso.new(interchange_level=1, vol_ident="BLOOD_ISLAND")

    if not files:
        # Fall back to every file in the staging directory.
        import os

        for name in sorted(os.listdir(staging)):
            files.append(("/%s;1" % name.upper(), os.path.join(staging, name)))

    for iso_name, source in files:
        iso.add_file(source, iso_path=iso_name)

    iso.write(output)
    iso.close()
    print("wrote %s with %d file(s)" % (output, len(files)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
