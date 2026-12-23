#include <cstdint>
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/plugin.h>

MYMOD(net.rizky.noenexcamera, No Enex Camera Safe Rollback, 1.1, Rizky)
NEEDGAME(com.rockstargames.gtasa)

#if !defined(AML64)
#error This plugin is intended only for GTA SA Android ARM64.
#endif

// Safety rollback for v1.0.
//
// The previous build modified executable instructions at
// CEntryExit::TransitionStarted+0x29C and +0x2B0. The user's crash log
// reported SIGILL with PC exactly at +0x29C. Until the runtime cause can
// be isolated on-device, this build deliberately does not modify game code.
// This prevents this plugin from introducing another instruction patch
// crash, but the camera-removal feature is temporarily inactive.

ON_MOD_LOAD()
{
    logger->SetTag("No Enex Camera");
    const uintptr_t gameBase = aml->GetLib("libGTASA.so");
    if (!gameBase)
    {
        logger->Error("libGTASA.so not found. Safe rollback loaded without patching.");
        return;
    }

    logger->Info("Safe rollback v1.1 loaded. No executable memory was modified; ENEX camera patch is disabled pending a safe runtime fix.");
}
