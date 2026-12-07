# Cross-platform development

The repository name stays drum_along_mac; the codebase targets Windows x64 (AVX2) and macOS ARM64 (macOS 15+). Linux is used for engine regression tests.

- `main`: stable, shared source. Merge after all three CI jobs succeed.
- `feature/*`: short-lived feature branches based on main.
- Platform differences belong in CMake, bundle handling, and host/platform interfaces; DSP, model weights, MIDI scheduling and tests are shared.
- Preserve plugin class IDs and existing parameter IDs, and verify state compatibility for new parameters.
- Keep upstream attribution and licenses. Upstream is https://github.com/Kemerd/drum_along; integrate upstream changes on a separate branch and test before merging.

## CI and distribution

[Cross-platform CI](https://github.com/honkkis/drum_along_mac/actions/workflows/macos.yml) runs on pushes and pull requests. Windows and macOS jobs build the plugin, run Steinberg's validator, check bundled weights, and exercise both plugin variants against the standalone engine, all meters, and all styles. Linux also checks exact 4/4 MIDI compatibility with the pre-meter port and block-size independence.

Successful native jobs upload drum_along-windows-x64.zip and drum_along-macos-arm64.zip as workflow artifacts. For a tagged release, use artifacts from the same tested commit and include the license and third-party notices. macOS public distribution additionally requires appropriate Developer ID signing and notarization; CI artifacts are for testing.
