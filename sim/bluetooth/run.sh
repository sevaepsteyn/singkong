#!/bin/sh
# The commands of the simulated wheel's Bluetooth radio. The helper is built with the Swift that comes with macOS; nothing is
# installed. No command, "help" or a word that is not a command prints the help below and starts nothing.
# The options of page and live are at the top of page.mjs and live.mjs.
set -e
here=$(cd "$(dirname "$0")" && pwd)

# What each command is for
help() {
  cat <<'END'
Lets a phone app connect to the simulated wheel, with this Mac as the Bluetooth radio.

  sim/bluetooth/run.sh page    for the wheel in the 3D page: prints a key and an address to open
  sim/bluetooth/run.sh live    for a wheel in this terminal, ridden with the keys; no page, no key

Run only one of these two at a time: only one can be the radio. Ctrl-C stops it.

  sim/bluetooth/run.sh log     what phones wrote to the wheel; --last for the last session only
  sim/bluetooth/run.sh build   only builds the radio's program
  sim/bluetooth/run.sh test    tests the radio's program, without Bluetooth
  sim/bluetooth/run.sh help    this text

More: docs/bluetooth-feasibility.md
END
}

# Builds build/wheel. The usage text in Info.plist goes into the program itself: macOS wants it from anything that uses Bluetooth
build() {
  mkdir -p "$here/build"
  swiftc -O -o "$here/build/wheel" "$here/Pipe.swift" "$here/helper/main.swift" \
    -Xlinker -sectcreate -Xlinker __TEXT -Xlinker __info_plist -Xlinker "$here/Info.plist"
}

command=${1:-help}
[ $# -eq 0 ] || shift
case "$command" in
  page) build; exec node "$here/page.mjs" "$@" ;;
  live) build; exec node "$here/live.mjs" "$@" ;;
  log) exec node "$here/log.mjs" "$@" ;;
  build) build ;;
  test)
    mkdir -p "$here/build"
    swiftc -O -o "$here/build/test" "$here/Pipe.swift" "$here/test/main.swift"
    "$here/build/test" ;;
  help|-h|--help) help ;;
  start) { echo '"start" is gone: it only replayed a recording. Use "page" for the 3D page, or "live" for a wheel in the terminal.'; echo; help; } >&2; exit 2 ;;
  *) { echo "\"$command\" is not a command."; echo; help; } >&2; exit 2 ;;
esac
