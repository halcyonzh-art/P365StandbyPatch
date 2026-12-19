#include <stdbool.h>
#include <stddef.h>
#include "../libs/NickelHook/NickelHook.h"

static bool deep = false;

static void (*orig_setDeepSuspend)(void *self, bool v);
static bool (*orig_canSuspend)(void *self);

void p365_setDeepSuspend(void *self, bool v) {
    deep = v;
    orig_setDeepSuspend(self, v);
}

bool p365_canSuspend(void *self) {
    if (deep)
        return orig_canSuspend(self);
    return false;
}

static int p365_init(void) {
    nh_log("P365StandbyFix: active");
    return 0;
}

static struct nh_info P365Info = {
    .name            = "P365StandbyFix",
    .desc            = "Disable idle standby while reading (fixes first-long-press bug on Clara BW P365)",
    .uninstall_flag  = "/mnt/onboard/p365standbyfix_uninstall",
    .uninstall_xflag = NULL,
    .failsafe_delay  = 10,
};

static struct nh_hook P365Hooks[] = {
    {
        .sym     = "_ZN12PowerManager14setDeepSuspendEb",
        .sym_new = "p365_setDeepSuspend",
        .lib     = "libnickel.so.1.0.0",
        .out     = nh_symoutptr(orig_setDeepSuspend),
        .desc    = "track deep sleep state",
    },
    {
        .sym     = "_ZN12PowerManager10canSuspendEv",
        .sym_new = "p365_canSuspend",
        .lib     = "libnickel.so.1.0.0",
        .out     = nh_symoutptr(orig_canSuspend),
        .desc    = "block idle standby",
    },
    {0},
};

__attribute__((visibility("default")))
const struct nh NickelHook = {
    .init = &p365_init,
    .info = &P365Info,
    .hook = P365Hooks,
};
