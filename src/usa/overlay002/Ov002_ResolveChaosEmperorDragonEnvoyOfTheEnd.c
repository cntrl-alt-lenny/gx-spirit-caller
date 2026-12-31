#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveChaosEmperorDragonEnvoyOfTheEnd(Ov002Effect *self) {
    int player, i;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        EFFECTS.targetIndex = 0;
        for (player = 0; player < 2; player++) {
            for (i = 0; i <= 10; i++) {
                if (Ov002_CanSlotGoToGrave(player, i)) {
                    EFFECTS.targetIndex++;
                }
            }
        }
        Ov002_SendSlotsToGrave(self, -1);
        return 0x7f;
    case 0x7f:
        player = self->player;
        if (gOv002_Duel.players[player & 1].handCount == 0) {
            return 0x7e;
        }
        Ov002_SendHandCardToGrave(player, gOv002_Duel.players[player & 1].hand, 0);
        EFFECTS.targetIndex++;
        return 0x7f;
    case 0x7e:
        player = 1 - self->player;
        if (gOv002_Duel.players[player & 1].handCount == 0) {
            return 0x7d;
        }
        Ov002_SendHandCardToGrave(player, gOv002_Duel.players[player & 1].hand, 0);
        EFFECTS.targetIndex++;
        return 0x7e;
    case 0x7d:
        Ov002_DealEffectDamage(self, 1 - self->player, EFFECTS.targetIndex * 0x12c);
        return 0;
    }
    return 0;
}
