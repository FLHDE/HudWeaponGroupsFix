#include "utils.h"
#include "Freelancer.h"

struct BatteryCountText : public FlUiElement
{
    int Transform_Hook(DWORD type, DWORD param1, DWORD param2);
};

// Hooks the code that initially changes the position of the battery count text
// prior to starting the minimize animation. Here we want to do the same for the three WG buttons.
int BatteryCountText::Transform_Hook(DWORD type, DWORD param1, DWORD param2)
{
    // Call the original function
    int result = Transform(type, param1, param2);

    return result;
}

void Init()
{
    #define SHIELD_BATTERY_BUTTON_MOVE_ADDR (0x4DD356)
    Hook(SHIELD_BATTERY_BUTTON_MOVE_ADDR, &BatteryCountText::Transform_Hook, 6);
}

// The Adv Wide HUD mod make it so that three Weapon Group (WG) buttons follow the
// Shield Battery Count Text at all times. However, there is one instance where this goes wrong,
// namely when minimizing the HUD. The animation code manually changes the position of the battery
// count text to move it below the screen prior to the start of the actual animation.
// This is done to fix the flickering for the battery count text. But since the WG buttons do not
// catch up until the next frame, the WG buttons are the ones flickering.
// We fix this by hooking the position update call for the battery count text and
// doing the same for the three WG buttons.
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hinstDLL);
        Init();
    }

    return TRUE;
}
