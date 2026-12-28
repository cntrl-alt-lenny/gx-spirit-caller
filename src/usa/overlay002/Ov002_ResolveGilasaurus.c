#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side : 1;
    u16 pad2 : 15;
    u16 pad4 : 2;
    u16 blocked : 1;
    u16 pad5 : 13;
} S;
typedef struct { char pad[0x5a8]; int state; } State;
extern State gOv002_Chain;

extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestGraveCardChoice(int player, int effectId, int filter);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveGilasaurus(S *p) {
    if (p->blocked) return 0;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_ListCards(1 - p->side, p->id, 0) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(1 - p->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(1 - p->side) == 0) return 0;
        Ov002_RequestCardPrompt(1 - p->side, p->id);
        return 0x7f;
    case 0x7f:
        if (gOv002_Duel.replyValues[0] == 0) return 0;
        Ov002_RequestGraveCardChoice(1 - p->side, p->id, 0);
        return 0x7e;
    case 0x7e:
        {
            int idx;
            int side = 1 - p->side;
            idx = Ov002_FindInGrave(side, gOv002_Duel.replyValues[0]);
            /* Reusing the index for the address saves a register move. */
            idx = (int)&gOv002_Duel.players[side & 1].grave[idx];
            Ov002_StartSpecialSummonAskPosition(side, (void *)idx, 1, 0);
            return 0x7d;
        }
    }
    return 0;
}
