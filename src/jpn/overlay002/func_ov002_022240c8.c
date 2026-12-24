typedef unsigned short u16;

struct Self {
    char _pad0[4];
    struct {
        u16 b0 : 1;
        u16 b1 : 1;
        u16 flag : 1;
    } f4;
};

extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_0223de48(void *self, int i, int *out);
extern int func_ov002_0223dda4(void *self, int idx);
extern int func_ov002_021d6718(void *self, int a, int b, int c, int d);
extern void func_ov002_021d630c(void *self, int a, int b, int c);

int func_ov002_022240c8(struct Self *self) {
    if (self->f4.flag)
        return 0;
    if (func_ov002_0223de48(self, 0, 0) != 0) {
        int r = func_ov002_0223dda4(self, 0);
        int player = r & 0xff;
        u16 v = r;
        unsigned char idx = (int)v >> 8;
        int off = (player & 1) * 0x868;
        int rec = (short)idx * 20;
        if (*(u16 *)(data_ov002_022cf0c4 + off + rec) == 0) {
            if (*(u16 *)(data_ov002_022cf0c2 + off + rec) != 0)
                func_ov002_021d6718(self, player, idx, 1, 1);
            else
                func_ov002_021d630c(self, player, idx, 1);
        }
    }
    return 0;
}
