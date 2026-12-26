#!/bin/sh
# Builds, tests and starts the Bluetooth helper with the Swift that comes with macOS. Nothing is installed.
#   sim/bluetooth/run.sh test             the replay logic's tests; no radio
#   sim/bluetooth/run.sh build            makes sim/bluetooth/build/wheel
#   sim/bluetooth/run.sh start [options]  builds, then starts advertising; Ctrl-C stops it. Options: see helper/main.swift
set -e
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$here/build"
case "$1" in
  test)
    swiftc -O -o "$here/build/test" "$here/Replay.swift" "$here/test/main.swift"
    "$here/build/test" "$here/recording.json" ;;
  build|start)
    # The usage text in Info.plist goes into the program itself: macOS wants it from anything that uses Bluetooth
    swiftc -O -o "$here/build/wheel" "$here/Replay.swift" "$here/helper/main.swift" \
      -Xlinker -sectcreate -Xlinker __TEXT -Xlinker __info_plist -Xlinker "$here/Info.plist"
    if [ "$1" = start ]; then shift; exec "$here/build/wheel" --recording "$here/recording.json" "$@"; fi ;;
  *) sed -n '2,5p' "$0"; exit 2 ;;
esac
