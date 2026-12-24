extern char *GetSystemWork(void);
extern void SysWork_SetMusic(unsigned int value);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetDuelist(int value);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int n);
extern void SysWork_RemoveMapMark(int n);
extern void MapPlace_Open(int arg);
extern void SysWork_MarkStoryDay(void);
struct Bit0 { unsigned int b : 1; };
struct Bits { unsigned int a : 1; unsigned int b : 1; };
void func_02017018(void *o) {
    char *w = GetSystemWork();
    if (((struct Bit0 *)(w + 0x8d8))->b == 0) return;
    switch (*(int *)(w + 0x920)) {
    case 1:
        if (SysWork_GetPlace() != 0x65) return;
        if (SysWork_GetDuelist() != 4) return;
        SysWork_RemoveMapMark(4);
        SysWork_AddMapMark(2);
        *(int *)((char *)o + 8) = 0x00200100;
        return;
    case 2:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 2) return;
            *(int *)((char *)o + 8) = 0x00200200;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            *(int *)(w + 0x900) |= 0x1000000;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x00200204;
                if (((struct Bits *)(w + 0x8e0))->b == 0)
                    --*(int *)(w + 0x924);
                SysWork_MarkStoryDay();
                return;
            } else {
                *(int *)((char *)o + 8) = 0x00200202;
                return;
            }
        case 2:
            *(int *)((char *)o + 8) = 0x00200203;
            if (((struct Bits *)(w + 0x8e0))->b == 0) {
                *(int *)(w + 0x920) = 2;
                *(int *)(w + 0x924) = 5;
            }
            SysWork_SetDuelist(0);
            return;
        }
        break;
    case 3:
        switch (*(int *)(w + 0x924)) {
        case 1:
            *(int *)(w + 0x924) = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) return;
            if (SysWork_GetDuelist() != 2) return;
            *(int *)((char *)o + 8) = 0x00200300;
            *(int *)(w + 0x8e0) = (*(int *)(w + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (((struct Bit0 *)(w + 0x8e0))->b != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                *(int *)((char *)o + 8) = 0x00200304;
                MapPlace_Open(0xb);
                SysWork_RemoveMapMark(2);
                if (((struct Bits *)(w + 0x8e0))->b == 0)
                    --*(int *)(w + 0x924);
                SysWork_SetMusic(0x14);
                return;
            } else {
                *(int *)((char *)o + 8) = 0x00200302;
                return;
            }
        case 2:
            *(int *)((char *)o + 8) = 0x00200303;
            if (((struct Bits *)(w + 0x8e0))->b != 0) return;
            *(int *)(w + 0x920) = 3;
            *(int *)(w + 0x924) = 5;
            return;
        }
        return;
    }
}

