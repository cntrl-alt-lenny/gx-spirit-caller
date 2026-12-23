extern int func_ov002_021c3a04(int arg0, int arg1);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021baf88(int a);
extern int func_ov002_021b9dec(int player, int slot);
extern int func_ov002_021bc7e8(int player, int owner, int slot);
extern int func_ov002_021bc1a8(int player, int slot);
typedef struct { int values[3]; } Ids;
extern Ids data_ov002_022c84dc;
extern unsigned char data_ov002_022cf08c[];

int func_ov002_0226dc20(int player)
{
    int count = func_ov002_021bc538(player);
    Ids ids = data_ov002_022c84dc;
    int found;
    int other;
    int j;
    unsigned char *p;
    int id;
    int k;
    int i;
    int offset;
    if (func_ov002_021baf88(0x13f2) > 0) return 0;
    other = 1 - player;
    offset = (other & 1) * 0x868;
    for (i = 0; i < 3; i++) {
        id = ids.values[i];
        found = 0;
        for (j = 0; j <= 4; j++) {
            if (id == func_ov002_021b9dec(player, j) && func_ov002_021bc7e8(player, player, j)) {
                found = 1;
                if (func_ov002_021bc1a8(player, j)) count++;
            }
        }
        p = data_ov002_022cf08c + offset;
        for (k = 0; k <= 4; p += 0x14, k++) {
            if (id == func_ov002_021b9dec(other, k) && func_ov002_021bc7e8(player, other, k) &&
                *(unsigned short *)(p + 0x38)) {
                found = 1;
                break;
            }
        }
        if (!(found | func_ov002_021c3a04(player, (unsigned short)id))) return 0;
    }
    return count != 0;
}








