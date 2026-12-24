#!/usr/bin/env bash
# Turns the packages for Linux and Windows into the files of a release.
# Usage: make-downloads.sh FOLDER
# FOLDER holds one package for each system. The other files are added to it.
set -euo pipefail
cd "$1"

unpacked=$(mktemp -d)
tar -xzf chess2d-*-linux-*.tar.gz -C "$unpacked"
unzip -q chess2d-*-windows-*.zip -d "$unpacked"

# Most people want one file that they can start. The names have no version, so
# that a link to the latest release never changes.
cp "$unpacked"/chess2d-*-linux-*/chess2d chess2d-linux
cp "$unpacked"/chess2d-*-windows-*/chess2d.exe chess2d-windows.exe

# Each program must come with its licences, so they are published beside it.
(cd "$unpacked"/chess2d-*-linux-*/ && tail -n +1 LICENSE.txt licenses/*) > LICENSES.txt

sha256sum chess2d-* | tee SHA256SUMS.txt
