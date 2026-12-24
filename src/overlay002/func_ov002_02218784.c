typedef unsigned short u16;
typedef struct Card {
    u16 id;
    u16 side : 1;
    u16 unused2 : 13;
    u16 flipped : 1;
    u16 unused3 : 1;
    u16 unused4 : 2;
    u16 blocked : 1;
    u16 unused7 : 2;
    u16 active : 1;
    u16 unused5 : 10;
    u16 pad[9];
    u16 effect;
    u16 owner : 1;
    u16 unused6 : 15;
} Card;
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
extern int Ov002_CountInGrave(int side, int id);
extern void Ov002_QueueGainLifePoints(int side, int amount);
int func_ov002_02218784(Card *card) {
    int i;
    if (card->blocked) return 0;
    switch (card->id) {
    case 0x1352:
        Ov002_QueueGainLifePoints(card->side, 1000);
        for (i = 0; i < Ov002_CountInGrave(card->side, card->id); i++) {
            Ov002_QueueGainLifePoints(card->side, 500);
        }
        break;
    case 0x135a:
        Ov002_DealEffectDamage(card, 1 - card->side, 700);
        for (i = 0; i < Ov002_CountInGrave(card->side, card->id); i++) {
            Ov002_DealEffectDamage(card, 1 - card->side, 300);
        }
        break;
    }
    return 0;
}

