#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);

/* Each player in turn, the turn player first, may remove cards from the other's graveyard. The
 * reply holds how many, then their copies. targetIndex counts the players. */
int Ov002_ResolveRemoveChosenGraveCopies(Ov002Effect *effect) {
    int player = DUEL.turnPlayer ^ EFFECTS.targetIndex;
    int i;
    int other;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        /* fall through */
    case 0x7f:
        if (Ov002_CanRemoveFromGrave(effect->player, 1 - player) == 0) {
            return 0x64;
        }
        if (Ov002_ListCards(player, effect->id, 0) == 0) {
            return 0x64;
        }
        Ov002_RequestCardPrompt(player, effect->id);
        return 0x7e;
    case 0x7e:
        if (DUEL.replyValues[0] == 0) {
            return 0x64;
        }
        Ov002_RequestCardListChoice(player, effect->id, 3);
        return 0x7d;
    case 0x7d:
        i = 0;
        if (i < DUEL.replyValues[0]) {
            other = 1 - player;
            do {
                int index = Ov002_FindInGrave(other, DUEL.replyValues[i + 1]);

                Ov002_QueueRemoveFromPlayByGraveCopy(other, &DUEL.players[other & 1].grave[index],
                        1);
                i++;
            } while (i < DUEL.replyValues[0]);
        }
        return 0x64;
    case 0x64:
        if (++EFFECTS.targetIndex < 2) {
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
