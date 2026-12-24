extern char *GetSystemWork(void);
extern void Mail_SendSpecial(int a0);
extern int SysWork_GetTimeSlot(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void SysWork_MarkStoryDay(void);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void func_02015dcc(int *o) {
    char *sw = GetSystemWork();
    int state;
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    state = *(int *)(sw + 0x920);
    if (state != 1) {
        if (state == 2) o[2] = 0x00160200;
        return;
    }
    switch (*(int *)(sw + 0x924)) {
    case 0: break;
    case 1:
        *(int *)(sw + 0x924) = 4;
    case 4:
        if ((unsigned int)SysWork_GetDay() >= (unsigned int)(*(int *)(sw + 0x8dc) + 2)) {
            if (SysWork_GetTimeSlot() >= 5) SysWork_AddMapMark(5);
            else SysWork_RemoveMapMark(5);
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) Mail_SendSpecial(9);
        }
        if (SysWork_GetPlace() != 0x65) return;
        if (SysWork_GetDuelist() != 5) return;
        o[2] = 0x00160100;
        x = *(int *)(sw + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)(sw + 0x8e0) = x;
        break;
    case 3:
        if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
        if (SysWork_GetDuelResult() == 0) {
            o[2] = 0x00160104;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x924) = *(int *)(sw + 0x924) - 1;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(5);
        } else {
            o[2] = 0x00160102;
        }
        break;
    case 2:
        o[2] = 0x00160103;
        if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
            *(int *)(sw + 0x920) = 1;
            *(int *)(sw + 0x924) = 5;
        }
        break;
    }
}
