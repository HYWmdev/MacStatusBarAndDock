# MacStatusBar&Dock R4 Final

This is the consolidated Rootless source for the 1.9.4plusx development branch. The accompanying English report covers the fixes in the accepted R4 release. Open the project in the repository root. Both final source changes are already applied.

## Version and provenance

The package keeps the version string `1.9.4plusx`. R4 is the release label. The private 1.9.4 line carries forward the 1.9.3plusx work. It does not imply a clean checkout or a complete merge of upstream v1.9.4. The packaged build records upstream origin df7865bb5fb863b6928d0eeb09d642f46f9488ea with local changes. The files under the repository root retain their original notices, upstream history, and in-tree documentation. Use this note and the English report for R4 scope.

The source starts from the Rootless the repository root tree of the R3 archive. The two approved R4 changes were applied in order with no fuzz. They update Stage Manager targeting, the terminal clip and opacity, and their regression tests. The source tree is otherwise unchanged from R3. The close opacity timing is adapted from the upstream v1.9.5.2 Genie and spring rules, as credited in `statusbar/MSBDGenieGeometry.h`.

- SHA-256 of R3 source archive  `d03021574e7ea58dd5d32f77ed71ff453de35ab1729a984063dfe9e524f9cdae`
- SHA-256 of accepted R4 Rootless package  `addb9704cb39e6a64bb3249422b058586048d1802ddf542862073edc5a85e8e3`

## Source map

- `statusbar/` contains the Stage Manager caller, Genie geometry, Metal renderer, shadow, title bar and window handoff.
- `dock/` contains side Dock positioning, App Library, Launchpad, menu previews, folder geometry and transitions.
- `macsettings/IconLayout.x` contains the MacPageDots guard for the native 48-cell folder. The Dock and MacPageDots components work together.
- `common/`, the preference bundles and `layout/` contain shared helpers and localization resources.

The 48-cell folder code is restricted to iPad mini 5 (iPad11,1 or iPad11,2) on iPadOS 17.1.1. This archive contains the Rootless tree only.

## Offline checks

From this directory, run `sh check-r4.sh` with a C compiler named `cc`, a POSIX shell, and Python 3. It compiles 29 Dock and folder checks and 9 Genie checks in a temporary directory, then runs the mesh geometry script. These checks exercise geometry, event sequences, and selection rules. They do not launch SpringBoard, UIKit or Metal.

## Build context

The project Makefile is in the repository root. The archived build used Theos, the iPhoneOS 16.5 SDK, Clang 21.1.8 and ld64 609. This review archive supplies source and its project resources. It excludes the external toolchain, SDK, installation packages and private build templates. A fresh build may differ byte for byte from the accepted package. The package hash identifies the build used for the release record.

See `LICENSE` and the license notices in the source tree.
