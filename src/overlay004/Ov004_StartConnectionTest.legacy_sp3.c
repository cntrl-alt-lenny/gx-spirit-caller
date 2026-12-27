#include "ov004_wifi.h"

typedef struct {
    void *(*alloc)(int unused, u32 size);
    void (*release)(int unused, void *ptr);
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
    u8 unk_0b;
} Params;

extern const Params gOv004_ConnectionTestParams;
extern int DwcAp_InitConnection(Params *settings);
extern void func_0203cb0c(int arg0, void *arg1);

void Ov004_StartConnectionTest(void) {
    WifiProfile *settings = Ov004_GetProfile();
    int linkType;
    Params params;

    Copy32(&gOv004_ConnectionTestParams, &params, sizeof(params));
    Ov004_GetScreenArgs(0, &linkType);
    if (linkType == 2) {
        params.unk_0a = 4;
    } else {
        params.unk_0a = settings->slot + 1;
    }
    if (DwcAp_InitConnection(&params) == 0) {
        func_02093bfc();
    }
    if (linkType == 0) {
        func_0203cb0c(settings->slot, settings);
    }
    Ov004_AddTask(UI_TASKS_FRAME, Ov004_CheckConnectionTest, 0, UI_TASK_PRIORITY);
}
