extern char data_ov002_022cf08c[];
extern char data_ov002_022d008c[];
extern int func_ov002_021babc8(int a, int b, int c);
extern int func_ov002_021de390(int a, int b, int c, int d);

int func_ov002_02256724(void)
{
    int p;
    int j;
    int i;
    char *q;
    for (i = 0; i < 2; i++) {
        p = *(int *)(data_ov002_022d008c + 0xcec) ^ i;
        q = data_ov002_022cf08c + (p & 1) * 0x868;
        for (j = 0; j <= 4; j++, q += 0x14) {
            if (func_ov002_021babc8(p, j, 0x16bf) != 0 && *(unsigned short *)(q + 0x36) != 0) {
                func_ov002_021de390(p, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
