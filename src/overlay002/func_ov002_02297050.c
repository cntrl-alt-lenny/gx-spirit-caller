struct Card97050 {
    unsigned short id;
    unsigned short player : 1;
    unsigned short unused : 11;
    unsigned short state : 2;
    unsigned short rest : 2;
};
extern unsigned int Card_GetType(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int func_ov002_021feb08(struct Card97050 *card);
int func_ov002_02297050(struct Card97050 *card) {
    if (Card_GetType(card->id) == 0x16) {
        if (Ov002_CountActiveCardsOf(1 - card->player, 0x17d4, -1)) return 1;
        if (card->state == 0) {
            if (Ov002_CountActiveCards(0x171d)) return 1;
        }
    } else if (Card_GetType(card->id) == 0x17) {
        if (Ov002_CountActiveCardsOf(1 - card->player, 0x17c6, -1)) return 1;
        if (card->state == 0) {
            if (Ov002_CountActiveCards(0x184f)) return 1;
        }
    } else {
        if (Ov002_CountActiveCardsOf(card->player, 0x1771, -1)) return 1;
    }
    return func_ov002_021feb08(card);
}
