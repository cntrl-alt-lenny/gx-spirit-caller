#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern void Ov002_QueueRemoveFromPlayByDeckId(int player, int cardId, int all, int opposing);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_RequestShowOtherDeck(int player);

static inline int isOtherPlayer(int player, const Ov002Effect *effect) {
    return player != effect->player;
}

/* Removes every monster in both decks and graves from play, the turn player's first, then
 * shuffles both decks. EFFECTS.targetIndex holds the player being worked on. */
int Ov002_ResolveInfernoTempest(Ov002Effect *effect, Ov002Effect *context) {
    const int player = EFFECTS.targetIndex;
    int i;
    int id;

    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (!Ov002_CanActivateEffect(effect, context)) {
            return 0;
        }
        EFFECTS.targetIndex = DUEL.turnPlayer;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        i = 0;
        if (i < DUEL.players[player & 1].deckCount) {
            do {
                id = DUEL.players[player & 1].deck[i].id;
                if (Card_IsMonster(id) != 0) {
                    Ov002_QueueRemoveFromPlayByDeckId(
                            player, id, 0, isOtherPlayer(player, effect));
                    return 0x7f;
                }
            } while (++i < DUEL.players[player & 1].deckCount);
        }
        return 0x7e;
    }
    case 0x7e: {
        for (i = DUEL.players[player & 1].graveCount - 1; i >= 0; i--) {
            if (Card_IsMonster(DUEL.players[player & 1].grave[i].id)) {
                Ov002_QueueRemoveFromPlayByGraveCopy(
                        player, &DUEL.players[player & 1].grave[i], isOtherPlayer(player, effect));
                return 0x7e;
            }
        }
        return 0x78;
    }
    case 0x78:
        EFFECTS.targetIndex = 1 - player;
        if (EFFECTS.targetIndex != DUEL.turnPlayer) {
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0x64;
    case 0x64:
        Ov002_RequestShowOtherDeck(1 - DUEL.turnPlayer);
        return 0x63;
    case 0x63:
        Ov002_RequestShowOtherDeck(DUEL.turnPlayer);
        return 0x62;
    case 0x62:
        Ov002_QueueDeckShuffle(DUEL.turnPlayer);
        return 0x61;
    case 0x61:
        Ov002_QueueDeckShuffle(1 - DUEL.turnPlayer);
        return 0;
    default:
        return 0;
    }
}
