extern int func_0202e1e0(int x);
extern int func_ov002_021b9dec(int player, int idx);
extern int func_ov002_021ba024(int a, int b, int c);
extern unsigned char data_ov002_022cf08c[];
int func_ov002_021bb718(int player, int want, int exclude)
{
    int i;
    int count = 0;
    if (func_0202e1e0(want)) {
        unsigned char *row = data_ov002_022cf08c + (player & 1) * 0x868;
        for (i = 0; i < 5; i++, row += 0x14) {
            if (func_ov002_021b9dec(player, i) > 0 && i != exclude && func_ov002_021ba024(player, i, want) && *(unsigned short *)(row + 0x38)) {
                unsigned int v = *(unsigned int *)(row + 0x40);
                if ((((v >> 1) | (v >> 2)) & 1) == 0)
                    count++;
            }
        }
    } else {
        unsigned char *row = data_ov002_022cf08c + (player & 1) * 0x868 + 0x64;
        for (i = 5; i <= 10; i++, row += 0x14) {
            int check = func_ov002_021b9dec(player, i);
            if (check > 0 && i != exclude && check == want && *(unsigned short *)(row + 0x38)) {
                unsigned int v = *(unsigned int *)(row + 0x40);
                if ((((v >> 1) | (v >> 2)) & 1) == 0)
                    count++;
            }
        }
    }
    return count;
}

