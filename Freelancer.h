#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define FILL_VFTABLE(tensPlace) \
    virtual void Vftable_x ##tensPlace## 0(); \
    virtual void Vftable_x ##tensPlace## 4(); \
    virtual void Vftable_x ##tensPlace## 8(); \
    virtual void Vftable_x ##tensPlace## C();

struct FlUiElement
{
    FILL_VFTABLE(0)
    FILL_VFTABLE(1)
    FILL_VFTABLE(2)
    FILL_VFTABLE(3)
    FILL_VFTABLE(4)
    FILL_VFTABLE(5)
    FILL_VFTABLE(6)
    FILL_VFTABLE(7)
    FILL_VFTABLE(8)
    FILL_VFTABLE(9)
    virtual void Vftable_xA0();
    virtual void Vftable_xA4();
    virtual int Transform(DWORD type, DWORD param1, DWORD param2); // 0xA8
};
