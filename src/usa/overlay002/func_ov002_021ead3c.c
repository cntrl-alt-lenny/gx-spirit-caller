typedef unsigned int u32;
typedef unsigned short u16;
struct Self { u16 id; };
struct Id { u32 id:13; };
struct Entry { u32 :9; u32 side:1; u32 slot:4; u32 :18; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022ce1a8[];
extern struct Entry data_ov002_022ce7a4[];
extern int func_ov002_021c1e10(struct Self *, int, int);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_021c8860(int player, int slot);
int func_ov002_021ead3c(struct Self *self, int player, int idx) {
    int off = (player & 1) * 0x868;
    int o = idx * 0x14;
    unsigned int i;
    if (((struct Id *)(data_ov002_022cf08c + off + 0x30 + o))->id == 0) return 0;
    if (idx >= 5) return 0;
    if (*(u16 *)(data_ov002_022cf0c4 + off + o) == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    switch (self->id) {
    case 0x12cd:
        for (i = 0; i < *(u32 *)(data_ov002_022ce1a8 + 0x5d4); i++) {
            int type = (unsigned char)data_ov002_022ce1a8[0x5dc+i];
            switch (type) {
            case 6: case 7: case 8:
                if (player == data_ov002_022ce7a4[i].side && idx == data_ov002_022ce7a4[i].slot)
                    return func_ov002_021c8390(player, idx) <= 2000;
            }
        }
        break;
    case 0x184b:
        return func_ov002_021c8860(player, idx) == 7;
    }
    return 0;
}





