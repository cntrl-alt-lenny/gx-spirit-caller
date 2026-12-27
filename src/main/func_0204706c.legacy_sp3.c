#include <nitro/mi.h>

struct State {
    char pad0[0x24];
    int state;
    char pad1[6];
    unsigned short text[26];
    char pad2[6];
    void *field68;
    int field6c;
    int field70;
    int field74;
};
extern struct State *gDwcControl;
extern int Dwc_HasError(void);
extern int func_02045678(void);
extern int func_020459c4(unsigned short *arr);
extern void Dwc_SetSessionState(int arg);
extern void DwcLogin_FailLogin(int a, int b);
extern void func_0205396c(void *name);

int func_0204706c(unsigned short *text, int unused, int a, int b)
{
    unsigned int len;
    if (text == 0) return 0;
    if (Dwc_HasError() != 0 || gDwcControl->state != 0) return 0;
    gDwcControl->field70 = a;
    gDwcControl->field74 = b;
    if (text == 0 || *text == 0) {
        len = 0;
    } else {
        MIi_CpuClear16(0, gDwcControl->text, 0x34);
        if ((unsigned int)func_020459c4(text) > 25) len = 25;
        else len = func_020459c4(text);
        MIi_CpuCopy16(text, gDwcControl->text, len * 2);
    }
    gDwcControl->text[len] = 0;
    if (func_02045678() != 4) {
        DwcLogin_FailLogin(2, -60010);
        return 1;
    }
    Dwc_SetSessionState(1);
    func_0205396c(gDwcControl->field68);
    return 1;
}
