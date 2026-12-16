typedef unsigned char u8;
typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;

extern void *func_020498f0(void);
/* These forwarding thunks preserve the underlying count and item results. */
extern int func_02068cb8(void *p);
extern void *func_02068cc8(void *p, int index);
extern unsigned int func_020459f0(unsigned int limit);
extern int func_02068a20(Obj02068ab4 *self, const u8 *name, int fallback);
extern void func_02068b1c(void *p0, void *p1, int unused2);
extern void func_02068ca8(void *p, int unused1, int unused2, int unused3);
extern int func_020b3870(int, int);
extern const int data_020bed38[];
extern unsigned char data_020ff974[];
#define LIST (*(void **)((char *)func_020498f0() + 0xe4))
void func_0204a174(void)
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
    if (func_02068cb8(LIST) <= 1) return;
    for (i = 0; i < func_02068cb8(LIST); i++) {
        int value = func_02068a20(func_02068cc8(LIST, i), data_020ff974, -1);
        if (value > maximum) maximum = value;
        sum += data_020bed38[i];
    }
    roll = func_020459f0(100);
    for (selected = 0; selected < func_02068cb8(LIST); selected++) {
        if (selected == func_02068cb8(LIST) - 1) break;
        if (selected > 0) previous = bounds[selected - 1];
        else previous = 0;
        percent = func_020b3870(data_020bed38[selected] * 100, sum);
        bounds[selected] = percent + previous;
        if (roll < (unsigned int)bounds[selected]) break;
    }
    if (maximum < 0x7fffffff) maximum++;
    func_02068b1c(func_02068cc8(LIST, selected), data_020ff974, maximum);
    func_02068ca8(LIST, 0, (int)data_020ff974, 0);
}
