typedef unsigned short u16;
typedef unsigned int u32;

extern char gOv002_Duel_RemovedCounts[];
extern int Ov002_CountFaceUpCards(int id);

typedef struct {
    u16 pad0;
    u16 side : 1;
    u16 mid : 5;
    u16 kind : 6;
    u16 rest : 4;
} Card;

int Ov002_CanActivatePrimalSeed(Card *p)
{
    if (*(u32 *)(gOv002_Duel_RemovedCounts + (p->side & 1) * 0x868) < 2) {
        return 0;
    }
    if (p->kind != 0x23) {
        if (Ov002_CountFaceUpCards(0x16cb) != 0 || Ov002_CountFaceUpCards(0x16e4) != 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
