extern int SysWork_GetTime(void);
extern void SysWork_SetTime(int v);

void SysWork_AddTime(int x) {
    int base = SysWork_GetTime();
    int v = (x * 255) / 255 + base;

    if (v > 255) {
        v = 255;
    }
    SysWork_SetTime(v);
}
