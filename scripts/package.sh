#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
for file in gcc-build/SD gcc-build/SD.info; do
    [ -s "$file" ] || { printf 'Missing %s; build first.\n' "$file" >&2; exit 1; }
done
mkdir -p dist
dist="$(pwd)/dist"
name=SuperDuper-3.50-test.1-m68k
stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT HUP INT TERM
mkdir -p "$stage/$name/docs"
install -m 755 gcc-build/SD "$stage/$name/SD"
install -m 644 gcc-build/SD.info "$stage/$name/SD.info"
# The Help menu searches for the guide alongside the executable.
install -m 644 docs/SuperDuper.guide "$stage/$name/SuperDuper.guide"
install -m 644 LICENSE README.md CHANGELOG.md "$stage/$name/"
install -m 644 docs/* "$stage/$name/docs/"
(cd "$stage" && zip -q -X -r "$name.zip" "$name")
mv "$stage/$name.zip" "$dist/$name.zip"
(cd "$dist" && sha256sum "$name.zip" > SHA256SUMS)
