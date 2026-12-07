# Build and test on Apple Silicon

Use an Apple Silicon Mac with macOS 15 or newer, Xcode, CMake 3.25 or newer, and Ninja. Select the full Xcode installation so the Steinberg SDK can run `xcodebuild`.

```sh
git clone --recursive https://github.com/honkkis/drum_along_mac.git
cd drum_along_mac
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
cmake --build build --target wav2mid drum_along vst3_check meter_test
ctest --test-dir build --output-on-failure
```

For an existing checkout, run `git submodule update --init --recursive` before configuring. For a CLI-only build, set `DRUMALONG_BUILD_VST3=OFF` in a separate build directory.

The build runs Steinberg's validator and locally signs `build/VST3/Release/drum_along.vst3`. Install the whole bundle in your per-user VST3 folder and rescan in the DAW.

```sh
mkdir -p "$HOME/Library/Audio/Plug-Ins/VST3"
ditto build/VST3/Release/drum_along.vst3 \
  "$HOME/Library/Audio/Plug-Ins/VST3/drum_along.vst3"
```

## Verify in a DAW

- **REAPER**. Put **drum_along (FX)** on a guitar or piano audio track. Route its MIDI to a separate drum instrument and verify that the source audio still passes through.
- **Ableton Live**. Put **drum_along (Instrument)** on a MIDI track, choose the source audio track as its sidechain, and route its MIDI output to a drum instrument on another track.
- Try each style, check Play, Timing Offset, and MIDI Channel, and save and reopen the project. Test with live input at 44.1 or 48 kHz and a 64- or 128-sample buffer, as well as a prerecorded track.
- The macOS CI job runs both classes through `vst3_check`, compares their MIDI events with `wav2mid`, and checks that all model and style files are present in the copied bundle. Its ZIP contains the locally signed build.

For a public download, re-sign the finished bundle with Developer ID, package it with the license and third-party notices in a DMG, and notarize and staple the DMG. Verify the download on another Mac. [Apple notarization documentation](https://developer.apple.com/documentation/security/notarizing-macos-software-before-distribution)

## Time signatures

Choose **Time Signature** in the generic REAPER plugin UI: 4/4 (default), 3/4, 6/8 or 12/8. Tempo is still detected from audio. Compound meters use dotted-quarter main beats; the existing neural model may confuse the pulse with subdivisions. The downbeat head is disabled outside 4/4; acoustic accents determine bar phase. Existing style/fill tables are adapted to each meter without changing the JSON schema. No automatic meter inference or retraining is included.

Run `cmake --build build --target meter_test && ctest --test-dir build --output-on-failure` to test the grid. The CLI tools accept `--meter 6/8` (or any of the four signatures).
