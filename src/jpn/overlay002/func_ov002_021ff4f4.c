struct Ov002Card { unsigned short id; unsigned short player : 1; unsigned short kind : 5; unsigned short : 10; };

extern char data_ov002_022cf1a8[];
extern int func_ov002_021bc538(int a);
extern int func_ov002_021bcf50(int a);

int func_ov002_021ff4f4(struct Ov002Card *arg0) {
    if ((*(unsigned int *)(data_ov002_022cf1a8 + (arg0->player & 1) * 0x868) >> 17) & 1) {
        return 0;
    }
    if (func_ov002_021bc538(arg0->player) == 0) {
        return 0;
    }
    if (arg0->kind > 10) {
        if (func_ov002_021bcf50(arg0->player) < 0) {
            return 0;
        }
    }
    return 1;
}
