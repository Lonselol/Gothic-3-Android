#!/usr/bin/env python3
"""The colours of the plants of eCVegetation_PS (Fix 1253): only numbers, no game data in the output.

  python kolory_roslin.py [--data FOLDER]

Every world file (.node, .lrentdat) of the Data folder that holds eCVegetation_PS is searched for its plant records
(44 B: u16 0, u16 mesh, float3 position, quaternion, float scale xz, float scale y, u32 colour ARGB). Written to
Download/kolory_roslin.txt: per file the number of plants and their mean colour, then the most common colours of all
and the mean of all - to see how the game's vertex colour of the plants is meant (x 1 or x 2).

Termux: once "termux-setup-storage" and "pkg install python".
"""
import os, re, struct, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import g3pak
import probki


def plants(blob):
    """The plant records after the last MeshFilePath of the file (as g3::loadSectorObjects)."""
    start = blob.rfind(b"MeshFilePath")
    if start < 0:
        return []
    out = []
    q, end = start, len(blob)
    while q + 44 <= end:
        if blob[q] == 0 and blob[q + 1] == 0 and blob[q + 43] == 0xff:
            mi = struct.unpack_from("<H", blob, q + 2)[0]
            f = struct.unpack_from("<9f", blob, q + 4)
            ql = f[3] * f[3] + f[4] * f[4] + f[5] * f[5] + f[6] * f[6]
            if (mi < 4096 and abs(ql - 1) < 1e-3 and 0.05 < f[7] < 20 and 0.05 < f[8] < 20
                    and abs(f[0]) < 5e5 and abs(f[2]) < 5e5 and f[1] == f[1]):
                out.append((mi, struct.unpack_from("<I", blob, q + 40)[0]))
                q += 44
                continue
        q += 1
    return out


def main():
    args = sys.argv[1:]
    data_dir = None
    if "--data" in args:
        i = args.index("--data")
        data_dir = args[i + 1]
    data_dir = probki.find_data(data_dir)
    archives = sorted(f for f in os.listdir(data_dir) if re.search(r"\.(pak|p\d\d)$", f, re.I))
    lines, total = [], Counter()
    for a in archives:
        try:
            pak, files = g3pak.open_pak(os.path.join(data_dir, a))
        except Exception as e:
            print(f"  {a}: skipped ({e})")
            continue
        for e in files:
            n = e["name"].lower()
            if not (n.endswith(".node") or n.endswith(".lrentdat")):
                continue
            try:
                blob = g3pak.extract(pak, e)
            except Exception:
                continue
            if b"eCVegetation_PS" not in blob:
                continue
            p = plants(blob)
            if not p:
                continue
            cols = Counter(c for _, c in p)
            total.update(cols)
            r = sum((c >> 16) & 255 for _, c in p) / len(p)
            g = sum((c >> 8) & 255 for _, c in p) / len(p)
            b = sum(c & 255 for _, c in p) / len(p)
            top = ", ".join(f"{c:08x} x{k}" for c, k in cols.most_common(3))
            lines.append(f"{e['name']}\t{len(p)} plants\tmean R {r:.0f} G {g:.0f} B {b:.0f}\ttop {top}")
            print(f"  {e['name']}: {len(p)} plants")
    out_dir = probki.STORAGE + "/Download" if os.path.isdir(probki.STORAGE + "/Download") else "."
    out = os.path.join(out_dir, "kolory_roslin.txt")
    n = sum(total.values())
    with open(out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n\n")
        if n:
            r = sum(((c >> 16) & 255) * k for c, k in total.items()) / n
            g = sum(((c >> 8) & 255) * k for c, k in total.items()) / n
            b = sum((c & 255) * k for c, k in total.items()) / n
            f.write(f"all: {n} plants, {len(total)} colours, mean R {r:.1f} G {g:.1f} B {b:.1f}\n")
            f.write("most common:\n")
            for c, k in total.most_common(30):
                f.write(f"  {c:08x}  x{k}\n")
    print(f"{len(lines)} files, {n} plants -> {out}")


if __name__ == "__main__":
    main()
