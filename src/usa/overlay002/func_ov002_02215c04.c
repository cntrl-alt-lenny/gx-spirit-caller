struct Obj {
    unsigned short id;
    unsigned short side : 1;
    unsigned short pad : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
};
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf1a8[];
extern char data_ov002_022cdba8[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c9ff4(int arg0, int arg1);
extern int func_ov002_021e277c(int arg0);
extern int func_ov002_022535a4(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02215c04(struct Obj *p) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (func_ov002_021c9ff4(p->side, p->id) == 0) return 0;
        if (func_ov002_021bc538(p->side) == 0) return 0;
        if (p->kind != 0x23) {
            if ((*(unsigned int *)(data_ov002_022cf1a8 + (p->side & 1) * 0x868) >> 16) & 1) return 0;
        }
        if (func_ov002_022535a4(p->side, p->id, 0) != 0) return 0x7f;
        func_ov002_021ae320(p->side, 0xd);
        return 0x7e;
    case 0x7f:
        func_ov002_0227acc8(p->side, data_ov002_022cdba8, 1, 0);
        return 0x7d;
    case 0x7e:
        func_ov002_0226af64(1 - p->side);
        return 0x7d;
    case 0x7d:
        func_ov002_021e277c(p->side);
        return 0x7c;
    }
    return 0;
}
