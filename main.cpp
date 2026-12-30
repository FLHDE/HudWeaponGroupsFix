#include "utils.h"
#include "HudWeaponGroups.h"


THud** tHudPtr;
DWORD weaponGroupsVftableAddr;

static THudWeaponGroups* GetHudWeaponGroups()
{
    THud* tHud = *tHudPtr;
    if (!tHud)
        return NULL;

    for (INT32 i = 0; i < tHud->size; ++i)
    {
        if (*tHud->fList[i] == weaponGroupsVftableAddr)
            return (THudWeaponGroups*) (((DWORD) tHud->fList[i]) - sizeof(THudWeaponGroups));
    }

    return NULL;
}

struct BatteryCountText : public FlUiElement
{
    // I set the return type of the hook function to void because
    // FL doesn't check the return value and because it's more convenient this way.
    void Transform_Hook(DWORD type, DWORD param1, DWORD param2);
};

// Hooks the code that initially changes the position of the battery count text
// prior to starting the minimize animation. Here we want to do the same for the three WG buttons.
void BatteryCountText::Transform_Hook(DWORD type, DWORD param1, DWORD param2)
{
    // Call the original function (change position)
    Transform(type, param1, param2);

    THudWeaponGroups* weaponGroups = GetHudWeaponGroups();
    if (!weaponGroups)
        return;

    // Call the same function with the same params on all three WG buttons
    for (int i = 0; i < WEAPON_GROUP_BUTTON_AMOUNT; ++i)
    {
        FlUiElement* wgButton = weaponGroups->fGroup[i];
        if (wgButton)
            wgButton->Transform(type, param1, param2);
    }
}

void Init()
{
    DWORD hudFacilityHandle = (DWORD) GetModuleHandle("HudFacility.dll");
    DWORD weaponGroupsHandle = (DWORD) GetModuleHandle("HudWeaponGroups.dll");
    if (!hudFacilityHandle || !weaponGroupsHandle)
        return;

    #define HUD_FACILITY_THUD_OFFSET (0xDBAC)
    #define THUD_WEAPON_GROUPS_VFTABLE_OFFSET (0x1995C)
    tHudPtr = (THud**) (hudFacilityHandle + HUD_FACILITY_THUD_OFFSET);
    weaponGroupsVftableAddr = weaponGroupsHandle + THUD_WEAPON_GROUPS_VFTABLE_OFFSET;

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
