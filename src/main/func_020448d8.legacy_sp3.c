typedef struct { unsigned char pad[0xe7]; unsigned char flag; unsigned char tail[0x18]; } Entry;
/* The original call supplies only the first argument of this forwarding thunk. */
extern int func_0204436c();
extern int func_02044384(void *self);
extern int func_020444b0(int arg);
extern int func_020444e4(unsigned short *p);
extern void func_02044724(Entry *base, int index);
extern int func_02044758(Entry *base);
extern int func_020447d8(void *self);
extern void func_0209448c(int unused0, int unused1, int unused2);
extern void func_020945f4(void *dst, int value, int size);
extern void func_02094688(const void *src, void *dst, int n);
extern int func_020a6720(void *a, void *b, int c);
extern void func_020a6858(unsigned short *table, unsigned int polynomial);

typedef struct {
    unsigned char pad[0xef];
    unsigned char mask;
    unsigned char id[0xe];
    unsigned short checksum;
} Block;

int func_020448d8(Block *self) {
    int valid[4];
    int i;
    int changed;
    Block *p;
    Block *q;
    int crc;
    func_020945f4(self, 0, 0x700);
    if (func_020444e4((unsigned short *)self) == 0) return -10001;
    func_020a6858((unsigned short *)&self[5], 0xa001);
    if (func_020444b0((int)self) == 0) return -10001;
    func_020945f4(valid, 0, 0x10);
    p = self;
    q = self;
    for (i = 0; i < 3; i++) {
        crc = func_020a6720((char *)self + 0x500, p, 0xfe);
        if (crc == self[i].checksum && func_020447d8(q) != 0) {
            valid[i] = 1;
        }
        p++;
        q++;
    }
    crc = func_020a6720((char *)self + 0x500, (char *)self + 0x300, 0xfe);
    if (crc == self[3].checksum) valid[3] = 1;
    if (valid[0] && valid[1] && valid[2] && valid[3]) {
        func_0204436c((int)self[0].id);
        return 0;
    }
    if (!valid[0] && !valid[1] && !valid[2] && !valid[3]) {
        func_02044758((Entry *)self);
        if (func_02044384(self)) return 0;
        return -10000;
    }
    if (!(valid[0] && valid[1]) && !(valid[2] && valid[3])) {
        func_02044758((Entry *)self);
        if (func_02044384(self)) return 0;
        return -10000;
    }
    if (!valid[0] && !valid[1]) {
        func_02044758((Entry *)self);
        if (func_02044384(self)) return -10003;
        return -10000;
    }
    if (!valid[0]) {
        func_02044724((Entry *)self, 0);
        func_02094688(self[1].id, self[0].id, 0xe);
        self[0].mask = self[1].mask;
    } else if (!valid[1]) {
        func_02044724((Entry *)self, 1);
        func_02094688(self[0].id, self[1].id, 0xe);
        self[1].mask = self[0].mask;
    }
    func_0204436c((int)self[0].id);
    if (!valid[2]) func_02044724((Entry *)self, 2);
    if (!valid[3]) func_0209448c(0, (int)&self[3], 0x100);
    changed = 0;
    for (i = 0; i < 3; i++) {
        if (!valid[i] && (self[0].mask & (1 << i))) {
            self[0].mask &= ~(1 << i);
            changed = 1;
            self[1].mask = self[0].mask;
        }
    }
    if (!func_02044384(self)) return -10000;
    if (changed) return -10002;
    return 0;
}
