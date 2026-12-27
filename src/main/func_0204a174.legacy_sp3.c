typedef unsigned char u8;
typedef struct {
    char _pad_18[0x18];
    void *field_18;
} Obj02068ab4;

extern void *DwcMatch_GetWork(void);
/* These forwarding thunks preserve the underlying count and item results. */
extern int GsBrowser_GetServerCount(void *p);
extern void *GsBrowser_GetServer(void *p, int index);
extern unsigned int Dwc_GetRandomValue(unsigned int limit);
extern int GsServer_GetIntField(Obj02068ab4 *self, const u8 *name, int fallback);
extern void func_02068b1c(void *p0, void *p1, int value);
extern void func_02068ca8(void *p, int unused1, int unused2, int unused3);
extern const int data_020bed38[];
extern unsigned char data_020ff974[];
#define LIST (*(void **)((char *)DwcMatch_GetWork() + 0xe4))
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
    if (GsBrowser_GetServerCount(LIST) <= 1) return;
    for (i = 0; i < GsBrowser_GetServerCount(LIST); i++) {
        int value = GsServer_GetIntField(GsBrowser_GetServer(LIST, i), data_020ff974, -1);
        if (value > maximum) maximum = value;
        sum += data_020bed38[i];
    }
    roll = Dwc_GetRandomValue(100);
    for (selected = 0; selected < GsBrowser_GetServerCount(LIST); selected++) {
        if (selected == GsBrowser_GetServerCount(LIST) - 1) break;
        if (selected > 0) previous = bounds[selected - 1];
        else previous = 0;
        percent = data_020bed38[selected] * 100 / sum;
        bounds[selected] = percent + previous;
        if (roll < (unsigned int)bounds[selected]) break;
    }
    if (maximum < 0x7fffffff) maximum++;
    func_02068b1c(GsBrowser_GetServer(LIST, selected), data_020ff974, maximum);
    func_02068ca8(LIST, 0, (int)data_020ff974, 0);
}
