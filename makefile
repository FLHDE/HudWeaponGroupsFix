# VC6 makefile

PLUGIN_NAME = HudWeaponGroupsFix

CPP_FLAGS = /c /O2 /nologo /W3 /WX /LD /MD /DNDEBUG
LD_FLAGS = /DLL /FILEALIGN:512 /NOLOGO /RELEASE
LIB_FLAGS = /NOLOGO /MACHINE:X86

$(PLUGIN_NAME).dll: main.obj utils.obj HudFacility.lib main.res
    link main.obj utils.obj HudFacility.lib main.res $(LD_FLAGS) /OUT:$(PLUGIN_NAME).dll

.cpp.obj::
    cl $(CPP_FLAGS) $<

main.res: main.rc
    rc /fo main.res main.rc

HudFacility.lib: HudFacility.def HudFacilityStub.obj
    lib $(LIB_FLAGS) /def:HudFacility.def /out:HudFacility.lib HudFacilityStub.obj

HudFacilityStub.obj:
    cl $(CPP_FLAGS) HudFacilityStub.cpp

clean:
    del *.dll *.obj *.RES *.lib *.exp
