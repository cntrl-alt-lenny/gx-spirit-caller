typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct { unsigned int id:13; unsigned int rest:19; } Slot;
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];
extern char data_ov002_022ce288[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotType(int player, int slot);
int func_ov002_021c1ef0(Card *card, int side, int slot) {
    int off = (side & 1) * 0x868;
    int pos = slot * 0x14;
    int id;
    if (((Slot *)((data_ov002_022cf16c + off + 0x30) + pos))->id == 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf1a4 + off + pos) == 0) return 1;
    if (*(int *)(data_ov002_022ce288 + 0x5c0) != 0) return 1;
    if (slot <= 4) {
        if (!((*(unsigned int *)(data_ov002_022cf1ac + off + pos) >> 6) & 1)) {
            id = Ov002_GetSlotCardId(side, slot);
            switch (id) { case 0x1386: case 0x1387: case 0x1388: return 0; }
        }
        if (Ov002_GetSlotType(side, slot) == 1) {
            if (Ov002_CountActiveCards(0x128b) != 0) return 0;
            if (Ov002_CountActiveCardsOf(1 - card->side, 0x1879, -1) != 0) return 0;
        }
        if (Ov002_CountActiveCardsOf(1 - card->side, 0x17dc, -1) != 0) {
            id = Ov002_GetSlotCardId(side, slot);
            switch (id) { case 0x17d2: case 0x17d3: case 0x17d4: return 0; }
        }
    }
    return 1;
}


