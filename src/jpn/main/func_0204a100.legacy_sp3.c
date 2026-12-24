typedef unsigned char u8;
typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;

extern void *DwcMatch_GetWork(void);
/* These forwarding thunks preserve the underlying count and item results. */
extern int func_02068c44(void *p);
extern void *func_02068c54(void *p, int index);
extern unsigned int func_02045948(unsigned int limit);
extern int func_020689ac(Obj02068ab4 *self, const u8 *name, int fallback);
extern void func_02068aa8(void *p0, void *p1, int unused2);
extern void func_02068c34(void *p, int unused1, int unused2, int unused3);
extern const int data_020bec44[];
extern unsigned char data_020ff894[];
#define LIST (*(void **)((char *)DwcMatch_GetWork() + 0xe4))
void func_0204a100(void)
{
    int i;
    unsigned int roll;
    int maximum;
    int sum;
    int selected;
    int previous;
    int percent;
    int bounds[6];
    maximum = 0;
    sum = 0;
    if (func_02068c44(LIST) <= 1) return;
    for (i = 0; i < func_02068c44(LIST); i++) {
        int value = func_020689ac(func_02068c54(LIST, i), data_020ff894, -1);
        if (value > maximum) maximum = value;
        sum += data_020bec44[i];
    }
    roll = func_02045948(100);
    for (selected = 0; selected < func_02068c44(LIST); selected++) {
        if (selected == func_02068c44(LIST) - 1) break;
        if (selected > 0) previous = bounds[selected - 1];
        else previous = 0;
        percent = data_020bec44[selected] * 100 / sum;
        bounds[selected] = percent + previous;
        if (roll < (unsigned int)bounds[selected]) break;
    }
    if (maximum < 0x7fffffff) maximum++;
    func_02068aa8(func_02068c54(LIST, selected), data_020ff894, maximum);
    func_02068c34(LIST, 0, (int)data_020ff894, 0);
}
