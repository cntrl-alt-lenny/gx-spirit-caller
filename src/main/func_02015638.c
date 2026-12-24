extern char *GetSystemWork(void);
extern void Mail_SendSpecial(int v);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int Save_GetSchoolLevel(void);
extern int Duelist_GetRecord(int a, int b);
extern int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(int v);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int v);
extern void SysWork_RemoveMapMark(int v);
extern void SysWork_MarkStoryDay(void);

struct Bit02015638 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
};

void func_02015638(int *o) {
    char *sw = GetSystemWork();
    int x;

    if (((struct Bit02015638 *)(sw + 0x8d8))->b0 == 0) {
        return;
    }
    if (*(int *)(sw + 0x920) != 1) {
        return;
    }

    switch (*(int *)(sw + 0x924)) {
    case 0:
        break;
    case 1:
        *(int *)(sw + 0x924) = 4;
    case 4:
        if (Save_GetSchoolLevel() >= 0xb &&
            Duelist_GetRecord(0xf, 0) >= 1 &&
            SysWork_IsWeekday() != 0 &&
            SysWork_GetTimeSlot() >= 5) {
            SysWork_AddMapMark(7);
            if (((struct Bit02015638 *)(sw + 0x8e0))->b1 == 0) {
                Mail_SendSpecial(8);
            }
        } else {
            SysWork_RemoveMapMark(7);
        }
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 7) {
            return;
        }
        o[2] = 0x00120100;
        x = *(int *)(sw + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)(sw + 0x8e0) = x;
        break;
    case 3:
        if (((struct Bit02015638 *)(sw + 0x8e0))->b0 != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto nonzero;
        }
        o[2] = 0x00120104;
        if (((struct Bit02015638 *)(sw + 0x8e0))->b1 == 0) {
            *(int *)(sw + 0x924) = *(int *)(sw + 0x924) - 1;
        }
        SysWork_MarkStoryDay();
        SysWork_RemoveMapMark(7);
        break;
nonzero:
        o[2] = 0x00120102;
        break;
    case 2:
        o[2] = 0x00120103;
        if (((struct Bit02015638 *)(sw + 0x8e0))->b1 == 0) {
            *(int *)(sw + 0x920) = 1;
            *(int *)(sw + 0x924) = 5;
        }
        if (((struct Bit02015638 *)(sw + 0x8e0))->b1 != 0) {
            return;
        }
        SysWork_SetPlace(0);
        break;
    default:
        break;
    }
}
