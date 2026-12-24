typedef struct { unsigned int id:13; unsigned int player:1; unsigned int rest:18; } Card;
extern unsigned char data_ov002_022cf08c[];
extern unsigned char data_ov002_022cf098[];
extern unsigned char data_ov002_022d008c[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int Ov002_IsSpellTrapSetBlocked(int arg0);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountFreeSpellZones(int arg0);
extern int func_ov002_021c9b08(int arg0, int arg1);
extern int func_ov002_021c9b68(int arg0);
extern void func_ov002_0225968c(int bit0, int val5, int val8, int flag);
extern int func_ov002_022811fc(int player, int id);
extern int func_ov002_022818c4(int arg0);

int func_ov002_02298658(int player) {
    int selected = -1;
    unsigned int i;
    int id;
    int offset;
    Card *card;
    unsigned char *row;
    int fallback = -1;
    if (Ov002_CountFreeSpellZones(player) >= 2 &&
        func_ov002_021c9b68(player) != 0 &&
        func_ov002_022818c4(player) != 0) {
        offset = (player & 1) * 0x868;
        i = 0;
        if (i < *(unsigned int *)(data_ov002_022cf098 + offset)) {
            row = data_ov002_022cf08c + offset;
            card = (Card *)(row + 0x120);
            do {
            id = card->id;
            if (Card_IsMonster(id) == 0 && func_ov002_021c9b08(player, id) != 0 &&
                func_ov002_022811fc(player, id) != 0 && Ov002_IsSpellTrapSetBlocked(id) == 0) {
                fallback = 1;
                if (Card_GetType(id) == 0x16) {
                    if (Card_GetIcon(id) == 5 || Ov002_CountActiveCards(0x1390) != 0)
                        fallback = 1;
                    else
                        fallback = 0;
                }
                if (player != card->player) fallback = 0;
                switch (id) {
                case 0x10dd: fallback = 1; break;
                case 0x131e: fallback = 1; break;
                case 0x138f: fallback = 0; break;
                case 0x1435: fallback = 1; break;
                }
                {
                    int accept = fallback;
                    fallback = i;
                    if (accept != 0) {
                        selected = i;
                        break;
                    }
                }
            }
                card++;
                i++;
            } while (i < *(unsigned int *)(row + 0xc));
        }
        if (selected < 0 && fallback >= 0 && Ov002_CountSpellsAndTraps(player) == 0 &&
            *(unsigned int *)(data_ov002_022cf098 + offset) >= 5) selected = fallback;
        if (selected >= 0) {
            *(int *)(data_ov002_022d008c + 0xd6c) = player;
            func_ov002_0225968c(player, 11, selected, 7);
            *(int *)(data_ov002_022d008c + 0xd54) = 1;
            return 1;
        }
    }
    return 0;
}


