extern char *GetSystemWork(void);
extern int SysWork_GetDay(void);
extern int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int Ov000_GetMenuChoice(void);

struct Bit02014814 {
    unsigned int b0 : 1;
};

void func_02014814(int *o) {
    char *sw = GetSystemWork();
    int x;

    if (((struct Bit02014814 *)(sw + 0x8d8))->b0 == 0) {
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
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) {
            return;
        }
        if (SysWork_GetPlace() != 0x6c) {
            return;
        }
        o[2] = 0x00090100;
        x = *(int *)(sw + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)(sw + 0x8e0) = x;
        break;
    case 3:
        if (Ov000_GetMenuChoice() == 2) {
            *(int *)(sw + 0x91c) = 0xa;
            *(int *)(sw + 0x920) = 1;
            *(int *)(sw + 0x924) = 1;
            *(int *)(sw + 0x8e0) |= 4;
            break;
        }
        if (((struct Bit02014814 *)(sw + 0x8e0))->b0 != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == 0) {
            o[2] = 0x00090101;
        } else {
            o[2] = 0x00090102;
        }
        break;
    case 2:
        o[2] = 0x00090103;
        break;
    default:
        break;
    }
}
