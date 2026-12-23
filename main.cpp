#include <cstdint>
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/plugin.h>

MYMOD(net.rizky.noenexcamera, No Enex Camera, 1.0, Rizky)
NEEDGAME(com.rockstargames.gtasa)

#if !defined(AML64)
#error This plugin is intended only for GTA SA Android ARM64 (v2.10).
#endif

namespace
{
    // GTA SA Android v2.10 ARM64, verified against the supplied libGTASA64.so.
    // These are the two BL instructions inside CEntryExit::TransitionStarted:
    //   +0x3CB2DC: CCamera::SetCamPositionForFixedMode(...)
    //   +0x3CB2F0: CCamera::TakeControlNoEntity(...)
    constexpr uintptr_t kSetFixedCameraCall = 0x003CB2DC;
    constexpr uintptr_t kTakeCameraControlCall = 0x003CB2F0;

    // Exact AArch64 BL encodings observed in the supplied game library.
    constexpr uint32_t kExpectedSetFixedCamera = 0x97F94481;
    constexpr uint32_t kExpectedTakeCameraControl = 0x97F93F8C;
    constexpr uint32_t kArm64Nop = 0xD503201F;

    bool PatchEnexCamera(uintptr_t gameBase)
    {
        const uintptr_t first = gameBase + kSetFixedCameraCall;
        const uintptr_t second = gameBase + kTakeCameraControlCall;

        // Fail closed: never patch an unknown game build.
        const uint32_t firstWord = aml->Read32(first);
        const uint32_t secondWord = aml->Read32(second);

        if (firstWord != kExpectedSetFixedCamera ||
            secondWord != kExpectedTakeCameraControl)
        {
            logger->Error(
                "Unsupported libGTASA build: ENEX camera call signatures do not match "
                "(%08X, %08X). No memory was changed.",
                firstWord, secondWord);
            return false;
        }

        // Remove only the two camera-control calls. Keep the rest of
        // CEntryExit::TransitionStarted intact so ENEX logic still runs.
        aml->PlaceNOP4(first, 1);
        aml->PlaceNOP4(second, 1);

        const bool firstPatched = aml->Read32(first) == kArm64Nop;
        const bool secondPatched = aml->Read32(second) == kArm64Nop;

        if (!firstPatched || !secondPatched)
        {
            logger->Error(
                "ENEX camera patch verification failed (first=%d, second=%d).",
                firstPatched ? 1 : 0, secondPatched ? 1 : 0);
            return false;
        }

        logger->Info("No Enex Camera enabled: both camera-control calls were disabled.");
        return true;
    }
}

ON_MOD_LOAD()
{
    logger->SetTag("No Enex Camera");

    const uintptr_t gameBase = aml->GetLib("libGTASA.so");
    if (!gameBase)
    {
        logger->Error("libGTASA.so was not found. Plugin was not applied.");
        return;
    }

    PatchEnexCamera(gameBase);
}
