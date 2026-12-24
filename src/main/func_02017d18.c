extern char *GetSystemWork(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int v);
extern void SysWork_RemoveMapMark(int v);
extern void SysWork_SetMusic(int v);
extern void SysWork_ClearMusic(void);
extern int StoryEvent_GetTrigger(int *dst);

struct Bit02017d18 {
    unsigned int b0 : 1;
};

void func_02017d18(int *o) {
    char *sw = GetSystemWork();
    int x;

    if (((struct Bit02017d18 *)(sw + 0x8d8))->b0 == 0) {
        return;
    }

    switch (*(int *)(sw + 0x920)) {
    case 1:
        if (SysWork_GetPlace() != 0x66) {
            return;
        }
        o[2] = 0x00270100;
        x = *(int *)(sw + 0x900);
        x |= 0x1000000;
        *(int *)(sw + 0x900) = x;
        break;
    case 2:
        if (StoryEvent_GetTrigger(o) != 4) {
            return;
        }
        o[2] = 0x00270200;
        SysWork_AddMapMark(2);
        SysWork_SetMusic(0x13);
        break;
    case 3:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 2) {
            return;
        }
        o[2] = 0x00270300;
        SysWork_RemoveMapMark(2);
        x = *(int *)(sw + 0x900);
        x &= ~0x1000000;
        *(int *)(sw + 0x900) = x;
        SysWork_ClearMusic();
        break;
    default:
        break;
    }
}
