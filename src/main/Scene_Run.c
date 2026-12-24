typedef struct { char pad[0x38]; int f38; int f3c; int f40; int f44; int f48; char pad2[0xb18]; int state; } State;
extern State gSharedState;
typedef struct { int (*callback)(void); long long seed; long long multiplier; long long increment; } Dispatch;
extern Dispatch data_02102c60;
extern int Scene_RequestByMode(int idx);
extern void Scene_Push(void);
extern int Scene_Pop(void);
extern void Scene_Reset(void);
extern void Scene_LeaveTitle(void);
extern void Scene_StartNext(void);
extern int Scene_LeaveMapOrRoom(void);
extern int Scene_LeaveAcademy(void);
extern void PlayerTitle_Unlock(int n);
extern void Mail_SendSpecial(int a0);
extern void SysWork_SetGameCleared(unsigned int value);
extern void Duelist_SetPosition(int arg0, int arg1, int arg2);
extern void SysWork_SetArea(int value);
extern void func_0201a32c(int n);

int Scene_Run(void) {
    State *p = &gSharedState;
    if (data_02102c60.callback != 0) {
        if ((data_02102c60.callback)() != 0) {
            switch (p->state) {
            case 2:
                Scene_LeaveTitle();
                data_02102c60.seed = gSharedState.f38;
                data_02102c60.multiplier = 0x5d588b656c078965LL;
                data_02102c60.increment = 0x00269ec3;
                gSharedState.f3c = 0;
                gSharedState.f40 = 0;
                gSharedState.f44 = 0;
                gSharedState.f48 = 0;
                break;
            case 6: Scene_LeaveMapOrRoom(); break;
            case 4:
                if (Scene_LeaveMapOrRoom() != 0) {
                    Scene_StartNext();
                    return 0;
                }
                break;
            case 8:
                if (Scene_LeaveAcademy() != 0)
                    p->state = Scene_Pop() - 1;
                break;
            case 10: p->state = Scene_Pop() - 1; break;
            case 12: p->state = Scene_Pop() - 1; break;
            case 14: p->state = Scene_Pop() - 1; break;
            case 16: p->state = Scene_Pop() - 1; break;
            case 18: p->state = Scene_Pop() - 1; break;
            case 20: p->state = Scene_Pop() - 1; break;
            case 22: p->state = Scene_Pop() - 1; break;
            case 24: p->state = Scene_Pop() - 1; break;
            case 26: p->state = Scene_Pop() - 1; break;
            case 28: p->state = Scene_Pop() - 1; break;
            case 30: p->state = Scene_Pop() - 1; break;
            case 32: p->state = Scene_Pop() - 1; break;
            case 34:
                PlayerTitle_Unlock(0x21);
                SysWork_SetGameCleared(1);
                Mail_SendSpecial(7);
                Mail_SendSpecial(10);
                p->state = Scene_Pop() - 1;
                p->state = Scene_Pop() - 1;
                Duelist_SetPosition(0, 0xd8000, 0xe4000);
                SysWork_SetArea(2);
                Scene_Push();
                p->state = 0x25;
                break;
            case 38: Scene_Reset(); break;
            case 36: Scene_Reset(); break;
            case 42: p->state = Scene_Pop() - 1; break;
            case 46: p->state = Scene_Pop() - 1; break;
            case 44:
                func_0201a32c(gSharedState.f3c);
                p->state = Scene_Pop() - 1;
                break;
            case 48: p->state = Scene_Pop() - 1; break;
            case 50: p->state = Scene_Pop() - 1; break;
            case 52: p->state = Scene_Pop() - 1; break;
            case 54: p->state = Scene_Pop() - 1; break;
            case 56: p->state = Scene_Pop() - 1; break;
            }
            Scene_StartNext();
        }
        return 0;
    } else {
        *(int *)&data_02102c60.callback = Scene_RequestByMode(p->state);
    }
    return 0;
}



