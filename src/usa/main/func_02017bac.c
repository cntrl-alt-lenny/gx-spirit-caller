extern char *GetSystemWork(void);
extern int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(int v);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_RemoveMapMark(int v);
extern void SysWork_MarkStoryDay(void);

struct Bit0 { unsigned int b : 1; };
struct Bits8e0 { unsigned int bit0 : 1; unsigned int bit1 : 1; };

void func_02017bac(void *o) {
    char *w = GetSystemWork();

    if (((struct Bit0 *)(w + 0x8d8))->b == 0) {
        return;
    }
    if (*(int *)(w + 0x920) != 1) {
        return;
    }

    switch (*(int *)(w + 0x924)) {
    case 1:
        *(int *)(w + 0x924) = 4;
        /* fallthrough */
    case 4:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 7) {
            return;
        }
        *(int *)((char *)o + 8) = 0x00260100;
        *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
        return;
    case 3:
        if (((struct Bits8e0 *)(w + 0x8e0))->bit0 != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto L_a18;
        }
        *(int *)((char *)o + 8) = 0x00260104;
        if (((struct Bits8e0 *)(w + 0x8e0))->bit1 == 0) {
            *(int *)(w + 0x924) -= 1;
        }
        SysWork_MarkStoryDay();
        SysWork_RemoveMapMark(7);
        return;
L_a18:
        *(int *)((char *)o + 8) = 0x00260102;
        return;
    case 2:
        *(int *)((char *)o + 8) = 0x00260103;
        if (((struct Bits8e0 *)(w + 0x8e0))->bit1 == 0) {
            *(int *)(w + 0x920) = 1;
            *(int *)(w + 0x924) = 5;
        }
        if (((struct Bits8e0 *)(w + 0x8e0))->bit1 != 0) {
            return;
        }
        SysWork_SetPlace(0);
        return;
    }
}
