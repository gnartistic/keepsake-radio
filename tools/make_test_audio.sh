#!/bin/sh
# Makes st1.wav and st2.wav (16-bit mono 22050 Hz) for the bench test, using macOS text-to-speech.
# Usage: tools/make_test_audio.sh <output folder, e.g. the SD card root>
set -e
out="${1:-.}"
tmp="$(mktemp -d)"
say -o "$tmp/st1.aiff" "Station one. If you can hear me, the speaker works. Turn the tuning knob to find station two."
say -o "$tmp/st2.aiff" "Station two. You found it. Turn the volume knob to make me louder or quieter."
for n in st1 st2; do
  afconvert -f WAVE -d LEI16@22050 -c 1 "$tmp/$n.aiff" "$out/$n.wav"
done
rm -rf "$tmp"
echo "Wrote $out/st1.wav and $out/st2.wav"
