extern char data_ov002_022cf08c[];
extern char data_ov002_022d008c[];
extern int data_ov002_022cd314[];

extern int func_ov002_021bc1a8(int a, int b);

struct Ov002Bits { unsigned int id : 13; };

int func_ov002_021bc47c(int side, int idx) {
    struct Ov002Bits *s = (struct Ov002Bits *)(data_ov002_022cf08c + (side & 1) * 0x868 + idx * 0x14 + 0x30);
    if (s->id) return 0;
    if (*(unsigned int *)(data_ov002_022d008c + 0xd0) & 1) {
        if (side == data_ov002_022cd314[0] && idx == data_ov002_022cd314[7]) {
            if (((struct Ov002Bits *)((char *)data_ov002_022cd314 + 0xc4))->id) return 0;
        }
        if (side == data_ov002_022cd314[1] && idx == data_ov002_022cd314[8]) {
            if (((struct Ov002Bits *)((char *)data_ov002_022cd314 + 0xd8))->id) return 0;
        }
    }
    return func_ov002_021bc1a8(side, idx) != 0;
}
