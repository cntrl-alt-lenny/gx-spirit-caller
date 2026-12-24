typedef struct {
    unsigned int lo9 : 9;
    unsigned int bit9 : 1;
    unsigned int hi22 : 22;
} Field8f8_bits;

typedef struct {
    char pad[0x8f8];
    Field8f8_bits field8f8;
} SysWork0201a3ec;

extern void *GetSystemWork(void);
extern int SysWork_GetWeekday(void);
extern int func_0201a384(int);
extern void Mail_SendSpecial(int);

int func_0201a3b8(void) {
    SysWork0201a3ec *sw = GetSystemWork();
    int result;
    result = func_0201a384(SysWork_GetWeekday());
    if (result != 0) {
        if (sw->field8f8.bit9 == 0) {
            sw->field8f8.bit9 = 1;
            Mail_SendSpecial(4);
        }
    }
    return result;
}
