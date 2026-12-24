extern char *GetSystemWork(void);
extern int SysWork_GetTimeSlot(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_IsWeekday(void);

struct Bit0 { unsigned int b : 1; };

void func_02018138(int *dst) {
    char *sw = GetSystemWork();
    unsigned int v;

    if (((struct Bit0 *)(sw + 0x8d8))->b == 0) return;
    if (*(int *)(sw + 0x920) != 1) return;

    v = SysWork_GetDay();
    if (v < (unsigned int)(*(int *)(sw + 0x8dc)) + 3) return;

    if (SysWork_IsWeekday() == 0) return;
    if (SysWork_GetTimeSlot() == 5) {
        dst[2] = 0x002a0100;
    }
}
