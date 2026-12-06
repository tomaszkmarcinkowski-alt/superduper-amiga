#!/usr/bin/env python3
"""Build a deterministic Test 4 ZIP from an already compiled Amiga binary."""
import hashlib
from pathlib import Path
import stat
import sys
import zipfile

build = Path(sys.argv[1])
dist = Path(sys.argv[2])
name = "SuperDuper-3.50-test.4-m68k"
files = {
    "SD": (build / "SD", 0o755),
    "SD.info": (build / "SD.info", 0o644),
    "SuperDuper.guide": (Path("docs/SuperDuper.guide"), 0o644),
}
for path in map(Path, ("LICENSE", "README.md", "CHANGELOG.md")):
    files[path.name] = (path, 0o644)
for path in Path("docs").iterdir():
    if path.is_file() and not path.name.startswith("."):
        files[f"docs/{path.name}"] = (path, 0o644)

dist.mkdir(parents=True, exist_ok=True)
archive = dist / (name + ".zip")
staging = dist / (name + ".zip.tmp")
with zipfile.ZipFile(staging, "w") as out:
    for label, (path, mode) in sorted(files.items()):
        entry = zipfile.ZipInfo(f"{name}/{label}", (1980, 1, 1, 0, 0, 0))
        entry.create_system = 3
        entry.external_attr = (stat.S_IFREG | mode) << 16
        data = path.read_bytes()
        if not data:
            raise ValueError(f"Package input is empty: {path}")
        out.writestr(entry, data, compress_type=zipfile.ZIP_DEFLATED,
                     compresslevel=9)
staging.replace(archive)
checksum = hashlib.sha256(archive.read_bytes()).hexdigest()
(dist / "SHA256SUMS").write_text(f"{checksum}  {archive.name}\n", encoding="ascii")
