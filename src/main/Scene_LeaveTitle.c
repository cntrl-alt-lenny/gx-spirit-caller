typedef struct {
    char pad[0x3c];
    int field3c;
    char pad2[0xb64 - 0x40];
    int field0xb64;
} Data02000e70;

extern Data02000e70 gSharedState;
extern void SysWork_ClearField0x810(void);
extern void Scene_Reset(void);
extern int Scene_ResumeSaved(void);
extern void Scene_StartNewGame(void);

void Scene_LeaveTitle(void) {
    Data02000e70 *p = &gSharedState;
    SysWork_ClearField0x810();
    switch (p->field3c) {
    case 0:
        Scene_Reset();
        break;
    case 1:
        if (Scene_ResumeSaved() == 0) {
            p->field0xb64 = 5;
        }
        break;
    case 2:
        Scene_StartNewGame();
        break;
    }
}
