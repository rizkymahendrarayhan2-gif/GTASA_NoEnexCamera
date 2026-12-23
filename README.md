# No Enex Camera — GTA SA Android 2.10 ARM64

AML plugin that disables the two camera-control calls used by
`CEntryExit::TransitionStarted` when starting an ENEX transition.

## Target

- GTA San Andreas Android v2.10, ARM64 only
- Android Mod Loader (AML)
- Output: `libnoenexcamera64.so`

## Implementation

The supplied `libGTASA64.so` was inspected as an AArch64 ELF. In
`CEntryExit::TransitionStarted`, the game calls:

- `CCamera::SetCamPositionForFixedMode` at offset `0x3CB2DC`
- `CCamera::TakeControlNoEntity` at offset `0x3CB2F0`

The plugin replaces only those two call instructions with AArch64 NOPs.
The remainder of the ENEX transition function is left intact.

The plugin checks both original instruction words before writing anything.
If the loaded game library does not match the expected signatures, it fails
closed and does not patch memory.

## Build

The GitHub Actions workflow builds the ARM64 shared library using Android NDK,
AML headers, and the AML PSDK. The resulting library is named
`libnoenexcamera64.so`.

## Important

This is a binary-specific patch based on the supplied game library. It must
still be tested in the target game. The build succeeding does not by itself
prove that every ENEX transition behaves correctly on-device.
