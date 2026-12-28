#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsCardVisible(int player, int area, int index); /* whether a card shows */
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* Goes through the top four cards of the deck: a card of frame 0 and level 3 or less is summoned, or
 * sent to the Graveyard if that is not possible. targets[0..3] keep the four copies, targets[4] whether
 * the player could Special Summon at the start, EFFECTS.targetIndex the number done. */
int Ov002_ResolveEnchantingFittingRoom(Ov002Effect *effect) {
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        for (i = 0; i < 4; i++) {
            if (i >= DUEL.players[effect->player & 1].deckCount) {
                break;
            }
            effect->targets[i] = DUEL.players[effect->player & 1].deck[i].index * 2 +
                    DUEL.players[effect->player & 1].deck[i].player;
        }
        effect->targets[4] = Ov002_CanSpecialSummon(effect->player);
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        i = EFFECTS.targetIndex;
        if (i == 4) {
            return 0x64;
        }
        if (DUEL.players[effect->player & 1].deckCount == 0) {
            return 0x64;
        }
        Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_REORDER_DECK_CARD),
                DECK, effect->targets[i], 0);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsCardVisible(effect->player, DECK, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(effect->player);
        }
        Ov002_QueueShowTargetAtDeckTop(effect->player);
        if (Card_GetFrame(DUEL.players[effect->player & 1].deck[0].id) == 0 &&
                (int)Card_GetLevel(DUEL.players[effect->player & 1].deck[0].id) <= 3) {
            if (effect->targets[4] != 0 && Ov002_CountFreeMonsterZones(effect->player) != 0) {
                Ov002_StartSpecialSummonAskPosition(effect->player,
                        DUEL.players[effect->player & 1].deck, 1,
                        effect->id << 16);
            } else {
                Ov002_SendDeckTopToGrave(effect->player, 1, 0);
            }
        } else {
            if (Ov002_IsCardVisible(effect->player, DECK, 0) == 0) {
                Ov002_QueueFlipDeckTopDisplay(effect->player);
            }
        }
        EFFECTS.targetIndex++;
        return 0x7f;
    case 0x64:
        Ov002_EndEventGroup();
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    default: return 0;
    }
}
