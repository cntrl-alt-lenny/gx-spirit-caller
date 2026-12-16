struct Ov000Motion {
    char pad[0x80];
    int x;
    int y;
    int startX;
    int startY;
    int deltaX;
    int deltaY;
    int word98;
    unsigned current : 8;
    unsigned target : 8;
    unsigned : 16;
};

extern struct Ov000Motion data_ov000_021c9c18[];
extern void func_ov000_021acdcc(struct Ov000Motion *p, int x, int y, int target);

int func_ov000_021b2350(unsigned *p) {
    func_ov000_021acdcc(&data_ov000_021c9c18[p[0]], p[1] << 12, p[2] << 12, p[3]);
    return 1;
}
