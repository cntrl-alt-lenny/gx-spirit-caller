typedef struct {
    char pad[0x44];
    int f44, f48, f4c, f50, f54, f58, f5c, f60;
} State;
extern int func_020221f8(int idx);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern unsigned int func_02006160(void);
extern int func_ov021_021aad88(void *o, int col, int idx);
extern int data_ov021_021ac794[];
extern unsigned char data_02104acc[];
int func_ov021_021aaa9c(State *s) {
    int flags = func_020221f8(0);
    s->f5c++;
    if (flags & 1) s->f60++;
    if (s->f5c >= 105 && s->f60 < 224) {
        if (++s->f54 >= 2) {
            s->f54 = 0;
            if (--s->f50 < 0) s->f50 = 255;
            if (++s->f58 >= 16) {
                s->f58 = 0;
                if (s->f48 < s->f44) {
                    func_ov021_021aad88(s, s->f4c, s->f48);
                } else {
                    func_ov021_021aad88(s, s->f4c, -1);
                    flags |= 1;
                }
                if (++s->f4c >= 16) s->f4c = 0;
                s->f48++;
            }
        }
    }
    *(volatile unsigned int *)0x0400101c = ((-s->f50 << 16) & 0x01ff0000) | 0x1f8;
    if (s->f5c >= 390) {
        int t = s->f5c - 390;
        int idx = t / 555;
        int rem = t % 555;
        flags &= ~6;
        if (idx >= 0 && idx < 11) {
            if (rem == 0) {
                func_020221e0(2, data_ov021_021ac794[idx]);
                flags |= 2;
            } else if (rem == 465) flags |= 4;
        }
    }
    {
        unsigned short keys = *(unsigned short *)(data_02104acc + 0x54);
        if (s->f60 >= 795) {
            if ((keys & 9) || func_02006160()) flags |= 8;
        }
    }
    func_020221e0(0, flags);
    return 1;
}
