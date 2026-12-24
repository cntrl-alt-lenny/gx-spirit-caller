#include "ov004_wifi.h"

extern u8 gOv004_TestSucceeded;

extern int func_0203cbc0(void);
extern int func_0203cc58(void);

void Ov004_CheckConnectionTest(UiTask *task, void *arg) {
    int result = func_0203cc58();
    if (result == 0) {
        return;
    }
    Ov004_HideSignalIcon();
    Ov004_StopSound();
    if (result > 0) {
        gOv004_TestSucceeded = 1;
        Ov004_PlaySound(UI_SOUND_TEST_SUCCESS);
    } else {
        Ov004_SetTestError(func_0203cbc0());
        Ov004_PlaySound(UI_SOUND_FAILURE);
    }
    Ov004_SetScreen(Ov004_FadeOutConnectionTest);
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
