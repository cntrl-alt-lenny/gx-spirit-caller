/* Scene_FollowStoryFromAcademy: state dispatcher on SysWork_GetNextScene()'s state getter
 * (0-10). Case 0 and default return 0 with no side effects. Case 1
 * checks a signed 5-bit field at bit 16 of SysWork_GetStoryEvent()[0x1c]; if it
 * equals 4, calls func_02012578(1), else gathers three separate
 * SysWork_GetStoryEvent() pointers and forwards packed sub-fields from each
 * into Duel_SetUpStory(). Every other case sets gSharedState+0xb64 to a
 * per-state value (some via Scene_Push() or Scene_Pop()-1,
 * case 4 doing the latter twice) and falls into a shared tail:
 * SysWork_SetNextScene(0), return 1. */

extern char gSharedState[];
extern char *SysWork_GetStoryEvent(void);
extern int SysWork_GetNextScene(void);
extern void Scene_Push(void);
extern int Scene_Pop(void);
extern void Scene_Reset(void);
extern void Duel_SetUpStory(int, int, int);
extern void func_02012578(int);
extern void SysWork_SetNextScene(int);

int Scene_FollowStoryFromAcademy(void) {
    char *sw = gSharedState;
    int state = SysWork_GetNextScene();

    switch (state) {
    case 1: {
        char *p1, *p2, *p3;
        int w0, w1, w2;
        int a0, a1, a2;
        if (((*(int *)(SysWork_GetStoryEvent() + 0x1c) << 0xb) >> 0x1b) == 4) {
            func_02012578(1);
        } else {
            p1 = SysWork_GetStoryEvent();
            p2 = SysWork_GetStoryEvent();
            p3 = SysWork_GetStoryEvent();
            w0 = *(int *)(p1 + 0x14);
            w1 = *(int *)(p2 + 0x1c);
            w2 = *(int *)(p3 + 0x1c);
            a0 = (unsigned int)(w0 << 0x18) >> 0x18;
            a1 = (w1 << 0xb) >> 0x1b;
            a2 = (w2 << 0x10) >> 0x18;
            Duel_SetUpStory(a0, a1, a2);
        }
        Scene_Push();
        *(int *)(sw + 0xb64) = 0x33;
        goto shared_tail;
    }
    case 2:
        Scene_Reset();
        goto shared_tail;
    case 3:
        Scene_Push();
        *(int *)(sw + 0xb64) = 0xd;
        goto shared_tail;
    case 4:
        *(int *)(sw + 0xb64) = Scene_Pop() - 1;
        *(int *)(sw + 0xb64) = Scene_Pop() - 1;
        goto shared_tail;
    case 5:
        Scene_Push();
        *(int *)(sw + 0xb64) = 0x29;
        goto shared_tail;
    case 6:
        *(int *)(sw + 0xb64) = Scene_Pop() - 1;
        goto shared_tail;
    case 7:
        *(int *)(sw + 0xb64) = 0x23;
        goto shared_tail;
    case 8:
        Scene_Push();
        *(int *)(sw + 0xb64) = 0x21;
        goto shared_tail;
    case 9:
        Scene_Push();
        *(int *)(sw + 0xb64) = 0x2b;
        goto shared_tail;
    case 10:
        Scene_Push();
        *(int *)(sw + 0xb64) = 0xb;
        goto shared_tail;
    default:
    case 0:
        return 0;
    }

shared_tail:
    SysWork_SetNextScene(0);
    return 1;
}
