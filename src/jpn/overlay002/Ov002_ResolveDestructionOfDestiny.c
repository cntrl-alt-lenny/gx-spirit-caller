#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/card_text.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveDestructionOfDestiny(Ov002Effect *p) {
    int i;
    int n;
    Ov002_BeginEventGroup();
    Ov002_SendDeckTopToGrave(p->player, 3, 0);
    n = 0;
    for (i = 0; i < (gOv002_Duel.players[p->player & 1].deckCount >= 3 ? 3 : gOv002_Duel.players[p->player & 1].deckCount); i++) {
        if (Card_IsMonster(gOv002_Duel.players[p->player & 1].deck[i].id) == 0) {
            Ov002CardWord *e = &gOv002_Duel.players[p->player & 1].deck[i];
            if (Ov002_GoesToGrave(e->index * 2 + e->player) != 0) {
                n++;
            }
        }
    }
    Ov002_DealEffectDamage(p, p->player, n * 1000);
    Ov002_EndEventGroup();
    return 0;
}
