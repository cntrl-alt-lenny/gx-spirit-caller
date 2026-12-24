struct Slot { unsigned int id : 13; };
extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char padding[0x864]; };
extern struct CountRow data_ov002_022cf09c[];
extern struct CountRow data_ov002_022cf0a4[];
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_0223cefc(int player, int id);
extern int func_ov002_0223ce28(int player, int kind, int idx);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForFutureFusion(int playerArg, int unused, int modeArg) {
    unsigned int player = playerArg;
    unsigned int mode = modeArg;
    unsigned int side;
    unsigned int offset;
    unsigned int i;
    if (mode == 0) {
        unsigned int count;
        side = player & 1;
        offset = side * 0x868;
        count = data_ov002_022cf0a4[side].count;
        i = 0;
        if (count > i) {
            struct Slot *slot;
            char *base = offset + data_ov002_022cf08c;
            slot = (struct Slot *)(base + 0x3a0);
            do {
                int id = slot->id;
                if (func_ov002_021ca310(player, id) != 0) {
                    if (func_ov002_0223cefc(player, id) != 0)
                        Ov002_AddToCardList(player, 12, i);
                }
                i++;
                slot++;
            } while (i < *(unsigned int *)(base + 0x18));
        }
    } else {
        unsigned int count;
        side = player & 1;
        offset = side * 0x868;
        count = data_ov002_022cf09c[side].count;
        i = 0;
        if (count > i) {
            char *base = offset + data_ov002_022cf08c;
            do {
                if (func_ov002_0223ce28(player, 13, i) != 0)
                    Ov002_AddToCardList(player, 13, i);
                i++;
            } while (i < *(unsigned int *)(base + 0x10));
        }
    }
}
