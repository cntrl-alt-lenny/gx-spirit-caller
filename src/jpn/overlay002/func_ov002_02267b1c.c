extern int func_ov002_021babc8(int a0, int a1, int a2);
extern int func_ov002_021b9dec(int a0, int a1);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
typedef struct { unsigned a:13; unsigned flag:1; unsigned b:8; unsigned id:8; unsigned c:2; } Flags;
typedef struct { Flags flags; char pad[16]; } Entry;
typedef struct { char pad[0x30]; Entry entry[10]; char tail[0x770]; } Bank;
extern Bank data_ov002_022cf08c[];
extern struct State { char pad[0xd28]; unsigned counter; } data_ov002_022d008c;
int func_ov002_02267b1c(int player) {
    while (data_ov002_022d008c.counter < 10) {
        int id = player ^ (data_ov002_022d008c.counter / 5);
        unsigned slot = data_ov002_022d008c.counter % 5 + 5;
        if (func_ov002_021babc8(id, slot, 0x1539)) {
            Flags *f = &data_ov002_022cf08c[id & 1].entry[slot].flags;
            unsigned packed = ((unsigned)(id << 31) & 0x80000000) | 0x4200000 | ((slot << 16) & 0x1f0000) | (unsigned short)func_ov002_021b9dec(id, slot);
            func_ov002_021e2fc4(packed, (unsigned short)(f->id * 2 + f->flag), 0);
            data_ov002_022d008c.counter++;
            return 0;
        }
        data_ov002_022d008c.counter++;
    }
    return 1;
}

