#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "Freelancer.h"

#define WEAPON_GROUP_BUTTON_AMOUNT 3

#define IMPORT __declspec(dllimport)
#define STDCALL __stdcall

// From Whiskas' HudWeaponGroups.dpr and Core.pas/HudFacility.pas
struct THudWeaponGroups {
    BYTE x00[0xC];
    FlUiElement* fOwner; // 0xC
    FlUiElement* fGroup[WEAPON_GROUP_BUTTON_AMOUNT]; // 0x10
    BYTE x1C[0xC];
};

struct THud {
    BYTE x00[0xC];
    PDWORD* fList; // 0xC
    INT32 size; // 0x10
};

EXTERN_C IMPORT void STDCALL _IHudFacility(DWORD& iHud);
