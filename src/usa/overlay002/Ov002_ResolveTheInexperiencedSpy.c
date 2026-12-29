#include "../game/ov002_effect_steps.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_selection.h"

int Ov002_ResolveTheInexperiencedSpy(Ov002Effect *effect) {
    int side;
    int negated = effect->effectNegated;
    int target = effect->targets[0] & 1;

    if (negated) {
        return 0;
    }
    side = effect->player;
    if (target == side) {
        return 0;
    }
    if (DUEL.players[(1 - side) & 1].handCount == 0) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_ShowPrompt(side, 0xf4);
        Ov002_StartKind7LocalSelection(Ov002_GetOpponentHandAction);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) {
            return RESOLVE_BEGIN;
        }
        {
            int picked = DUEL.selectedPlayer;
            Ov002CardWord *hand = DUEL.players[picked & 1].hand;
            int index = DUEL.selectedIndex;
            Ov002_QueueShowTargetCopy(picked, HAND, hand[index].index * 2 + hand[index].player);
            Ov002_QueueSendCardId(picked, hand[index].id);
            Ov002_QueueShowHandCard(picked, hand[index].index * 2 + hand[index].player);
        }
        return 0;
    }
    return 0;
}
