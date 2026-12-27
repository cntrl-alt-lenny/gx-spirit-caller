typedef unsigned short u16;
typedef int s32;

typedef struct {
    u16 id;
    u16 flag : 1;
    u16 pad : 5;
    u16 kind : 6;
    u16 rest : 4;
} Card;

extern s32 Ov002_GoesToGraveByOwnerAndKind(s32 a, s32 b);
extern s32 Ov002_CountListableCards(s32 player, s32 card, s32 filter);

s32 Ov002_CanActivateMiracleDig(Card *p) {
    if (Ov002_GoesToGraveByOwnerAndKind(p->flag, 1) == 0) {
        return 0;
    }
    if (p->kind != 0x23) {
        if (Ov002_CountListableCards(p->flag, p->id, 0) < 5) {
            return 0;
        }
    } else {
        if (Ov002_CountListableCards(p->flag, p->id, 0) < 3) {
            return 0;
        }
    }
    return 1;
}
