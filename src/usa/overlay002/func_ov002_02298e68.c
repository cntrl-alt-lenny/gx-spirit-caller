typedef unsigned int u32;
typedef struct { u32 id:13; u32 side:1; u32 pad:8; u32 tag:8; u32 rest:2; } Card;
extern char data_ov002_022cf08c[];
typedef struct { u32 count; char pad[0x864]; } CountRow;
extern CountRow data_ov002_022cf098[];
typedef struct { char pad[0xd60]; int key; int pad2[2]; int player; int owner; } State;
extern State data_ov002_022d008c;
extern int func_ov002_021c9d34(int arg0);
extern int func_ov002_0226ea58(int a, int b);
extern int func_ov002_021bbe70(int arg0);
extern int func_ov002_021bca30(int self, int id, int check);
extern int func_ov002_021bce20(int a);
extern int func_ov002_021bbc34(int self, int arg2);
extern int func_ov002_02281884(int player, int id);
extern int func_ov002_021bcca0(int self, int excludeKey);
extern int func_ov002_02253600(int player, int arg1, int arg2);
extern int func_ov002_02271988(int arg0, int arg1, int arg2);
int func_ov002_02298e68(int player) {
    int offset;
    unsigned int i;
    int id, accept;

    Card *card;
    int opponent;
    char *row;
    if (func_ov002_021c9d34(player) == 0) return 0;
    offset = (player & 1) * 0x868;
    i = 0;
    if (i < data_ov002_022cf098[player & 1].count) {
        row = data_ov002_022cf08c + offset;
        opponent = 1-player;
        card = (Card *)(row + 0x120);
        do {
            id = card->id;
            if (func_ov002_0226ea58(player, card->tag * 2 + card->side) & 0x10) {
                accept = 0;
                switch (id) {
                case 0x1386: case 0x1387: case 0x1388: case 0x16ec:
                case 0x1b2e: case 0x1b2f: accept = 1; break;
                case 0x147b: if (*(u32 *)(row + 0xc) == 1) accept = 1; break;
                case 0x154b:
                    if (func_ov002_021bbe70(opponent) != 0 && func_ov002_021bca30(player, id, 1) >= 3) accept = 1;
                    else accept = 0;
                    break;
                case 0x13b5:
                    if (func_ov002_021bce20(opponent) != 0 && func_ov002_021bca30(player, id, 1) >= 3) accept = 1;
                    else accept = 0;
                    break;
                case 0x1905: accept = func_ov002_021bbc34(player, id) == 0; break;
                case 0x19bc:
                    if (func_ov002_021bbc34(player, 0x1870) != 0 ||
                        (func_ov002_02281884(player, 0x18f6) != 0 &&
                        (func_ov002_02281884(player, 0x12e5) != 0 || func_ov002_02281884(player, 0x18fe) != 0))) accept = 1;
                    else accept = 0;
                    break;
                case 0x1870:
                    if (func_ov002_021bbc34(player, 0x1870) != 0 || func_ov002_021bbc34(player, 0x18f6) != 0) accept = 1;
                    else accept = 0;
                    break;
                case 0x185d:
                    if (func_ov002_021bcca0(player, -1) != 0 && func_ov002_02253600(player, id, 0) != 0) accept = 1;
                    else accept = 0;
                    break;
                }
                if (accept != 0) {
                    data_ov002_022d008c.player = player;
                    data_ov002_022d008c.owner = player;
                    {
                        Card *selected = (Card *)(row + 0x120);
                        int key = selected[i].tag * 2 + selected[i].side;
                        data_ov002_022d008c.key = key;
                    }
                    func_ov002_02271988(1, 0, 1);
                    return 1;
                }
            }
            card++;
            i++;
        } while (i < *(u32 *)(row + 0xc));
    }
    return 0;
}













