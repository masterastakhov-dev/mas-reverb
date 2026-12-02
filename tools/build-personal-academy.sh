#!/bin/bash
# Build the personal AU in a dedicated directory. Only the source paths are needed at build time.
set -euo pipefail
if [[ $# != 2 || ! -f "$1" ]]; then
    echo "Usage: $0 input.wav build-directory" >&2
    exit 2
fi
root=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$2"
build=$(cd "$2" && pwd)
assets="$build/personal-audio"
mkdir -p "$assets"
# Use the original stereo file for both conversions. The course is stored at 32 kHz.
afconvert -f WAVE -d LEI24@48000 -r 127 "$1" "$assets/snare.wav"
afconvert -f WAVE -d LEI24@32000 -r 127 "$1" "$assets/snare-32000.wav"
cp "$root/Resources/academy_course.ogg" "$assets/academy_course.ogg"
: > "$assets/subtle.txt"
cmake -S "$root" -B "$build" -DCMAKE_BUILD_TYPE=Release -DMAS_BUILD_TESTS=ON \
    -DMAS_NATIVE_TEST_ARCH="$(uname -m)" '-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64' \
    -DMAS_ACADEMY_PERSONAL_AUDIO="$assets" -DMAS_ACADEMY_AAX=OFF
cmake --build "$build" --config Release --target MasterSpaceAcademyTests --parallel 4
tests="$build/MasterSpaceAcademyTests_artefacts/Release/MasterSpaceAcademyTests"
"$tests" --bake-course "$assets/rendered.ogg" > "$assets/contrast.log"
awk '/dB relative difference/ && $2 < -35 {print $1}' "$assets/contrast.log" > "$assets/subtle.txt"
mv "$assets/rendered.ogg" "$assets/academy_course.ogg"
cmake --build "$build" --config Release --target MasterSpace20Academy_AU MasterSpaceAcademyTests --parallel 4
"$tests" --academy
