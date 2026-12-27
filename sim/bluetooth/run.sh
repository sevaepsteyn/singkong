#!/bin/sh
# Builds, tests and starts the Bluetooth helper with the Swift that comes with macOS. Nothing is installed.
#   sim/bluetooth/run.sh test             the replay logic's tests; no radio
#   sim/bluetooth/run.sh build            makes sim/bluetooth/build/wheel
#   sim/bluetooth/run.sh start [options]  builds, then starts advertising a replay of the recording; Ctrl-C stops it.
#                                         Options: see helper/main.swift. The log also goes to build/helper.log
#   sim/bluetooth/run.sh page [options]   builds, then starts the radio for the simulator's page (sim/web/): it prints the
#                                         address to open. The phone then talks to the wheel in the page: see page.mjs
#   sim/bluetooth/run.sh log [--last]     a summary of the audit log, log/audit.jsonl: every write a phone made in start
#                                         and live, by kind, and in full those that change the wheel
#   sim/bluetooth/run.sh live [options]   builds, then runs the live simulator behind the helper: see live.mjs
set -e
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$here/build"
case "$1" in
  log) shift; exec node "$here/log.mjs" "$@" ;;
  test)
    swiftc -O -o "$here/build/test" "$here/Replay.swift" "$here/test/main.swift"
    "$here/build/test" "$here/recording.json" ;;
  build|start|live|page)
    # The usage text in Info.plist goes into the program itself: macOS wants it from anything that uses Bluetooth
    swiftc -O -o "$here/build/wheel" "$here/Replay.swift" "$here/helper/main.swift" \
      -Xlinker -sectcreate -Xlinker __TEXT -Xlinker __info_plist -Xlinker "$here/Info.plist"
    if [ "$1" = live ]; then shift; exec node "$here/live.mjs" "$@"; fi
    if [ "$1" = page ]; then shift; exec node "$here/page.mjs" "$@"; fi
    if [ "$1" = start ]; then shift; exec node "$here/replay.mjs" "$@"; fi ;;
  *) sed -n '2,12p' "$0"; exit 2 ;;
esac
