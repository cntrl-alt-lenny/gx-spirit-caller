typedef struct {
    unsigned int id : 9;
    unsigned int side : 1;
    unsigned int pad10 : 5;
    unsigned int flag15 : 1;
    unsigned int flag16 : 1;
    unsigned int pad17 : 2;
    unsigned int kind : 4;
    unsigned int pad23 : 9;
} Card;
typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
    unsigned short pad3 : 5;
    unsigned short kind : 6;
    unsigned short pad12 : 4;
    char pad4[16];
    Card card;
} Self;
typedef struct {
    char pad[0x5d4];
    unsigned int count;
    char pad2[4];
    unsigned char kinds[1];
} State;
extern State gOv002_Chain;
extern Card gOv002_Chain_EventDetails[];
extern int Ov002_CanSpecialSummon(int a);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_HasFaceUpToonWorld(int arg);
int Ov002_CanActivateTimeMachine(Self *self) {
    int count = 0;
    unsigned int i;
    unsigned int result;
    unsigned char player, kind;
    unsigned short extra;
    struct CardEntry { unsigned int id : 13; unsigned int rest : 19; } *card;
    if (self->kind != 22) return 0;
    if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
    for (i = 0; i < gOv002_Chain.count; i++) {
        if (gOv002_Chain.kinds[i] == 22 &&
            gOv002_Chain_EventDetails[i].flag16 && gOv002_Chain_EventDetails[i].flag15 &&
            gOv002_Chain_EventDetails[i].kind == 14) count++;
    }
    if (count == 1 && self->card.flag16 && self->card.flag15 && self->card.kind == 14) {
        result = Ov002_FindCard(self->card.id);
        player = result;
        kind = (unsigned short)result >> 8;
        extra = result >> 16;
        if (Ov002_FindFreeMonsterZone(self->card.side) < 0) return 0;
        if (kind == 14) {
            card = Ov002_GetCardWord(player, kind, extra);
            if (Card_IsMonster(card->id) &&
                Ov002_CanSpecialSummonFromGrave(self->side, player, extra)) {
                if (!Card_IsToon(card->id) ||
                    !Card_IsSpecialSummonOnly(card->id) ||
                    Ov002_HasFaceUpToonWorld(self->side)) return 1;
            }
        }
    }
    return 0;
}

