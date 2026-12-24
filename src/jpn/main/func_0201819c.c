/* func_0201819c: system-work state-machine step handler, mode dispatch
 * on state[0x920] (values 1/2/3), with mode 3 running its own inner
 * sub-state dispatch on state[0x924] (values 0/1/4/3/2 + default).
 * Gated at entry by bit 0 of state[0x8d8]. Sibling of func_020147e0 /
 * func_02014af4 (same offsets, same coding idioms).
 */

extern char *GetSystemWork(void);
extern int StoryEvent_GetTrigger(int *o);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern int SysWork_GetPlace(void);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
extern void SysWork_SetMusic(unsigned int value);

struct Bit020181d0 {
    unsigned int b0 : 1;
};

void func_0201819c(int *o) {
    char *state = GetSystemWork();
    int mode;
    int x;

    if (((struct Bit020181d0 *)(state + 0x8d8))->b0 == 0) {
        return;
    }

    mode = *(int *)(state + 0x920);
    if (mode == 1) {
        goto mode1;
    }
    if (mode == 2) {
        goto mode2;
    }
    if (mode == 3) {
        goto mode3;
    }
    return;

mode1:
    if (StoryEvent_GetTrigger(o) != 4) {
        return;
    }
    if (SysWork_GetPartOfDay() != 2) {
        return;
    }
    *(int *)(state + 0x900) |= 0x1000000;
    o[2] = 0x002b0100;
    return;

mode2:
    if (SysWork_GetDuelist() != 0x4a) {
        return;
    }
    o[2] = 0x002b0200;
    SysWork_AddMapMark(6);
    *(int *)(GetSystemWork() + 0x8f8) |= 0x1000;
    SysWork_SetMusic(0x14);
    return;

mode3:
    switch (*(int *)(state + 0x924)) {
    case 0:
        break;
    case 1:
        *(int *)(state + 0x924) = 4;
    case 4:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 6) {
            return;
        }
        o[2] = 0x002b0300;
        SysWork_ClearMusic();
        x = *(int *)(state + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)(state + 0x8e0) = x;
        break;
    case 3:
        if (((struct Bit020181d0 *)(state + 0x8e0))->b0 != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == 0) {
            o[2] = 0x002b0301;
        } else {
            o[2] = 0x002b0302;
        }
        break;
    case 2:
        o[2] = 0x002b0303;
        SysWork_RemoveMapMark(6);
        SysWork_MarkStoryDay();
        *(int *)(state + 0x900) &= ~0x1000000;
        *(int *)(GetSystemWork() + 0x8f8) &= ~0x1000;
        break;
    default:
        break;
    }
}
