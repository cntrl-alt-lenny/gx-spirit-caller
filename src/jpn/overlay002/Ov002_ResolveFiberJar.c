#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern int Ov002_ReturnSlotsToDeck(Ov002Effect *effect, int mask);
extern int Ov002_QueueMoveCardFromSlotToDeckInBattle(Ov002Effect *effect, int combatant);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_QueueDeckShuffle(int player);

/* The field, the graves and both hands go back to the decks. Then each player draws five cards. */
int Ov002_ResolveFiberJar(Ov002Effect *effect) {
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_ReturnSlotsToDeck(effect, -1);
        if (effect->event == EVENT_AFTER_DAMAGE) {
            Ov002_QueueMoveCardFromSlotToDeckInBattle(effect, 0);
            Ov002_QueueMoveCardFromSlotToDeckInBattle(effect, 1);
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            Ov002_QueueCommand((u16)(((DUEL.turnPlayer ^ i) ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_RETURN_GRAVE_TO_DECK), 1, 0, 0);
        }
        return 0x7e;
    case 0x7e: {
        int player = DUEL.turnPlayer;

        if (DUEL.players[player & 1].handCount == 0) {
            return 0x7d;
        }
        Ov002_QueueMoveCopyHandToDeck(player, 0, 1);
        return 0x7e;
    }
    case 0x7d: {
        int player = 1 - DUEL.turnPlayer;

        if (DUEL.players[player & 1].handCount == 0) {
            return 0x7c;
        }
        Ov002_QueueMoveCopyHandToDeck(player, 0, 1);
        return 0x7d;
    }
    case 0x7c:
        for (i = 0; i < 2; i++) {
            Ov002_QueueDeckShuffle(DUEL.turnPlayer ^ i);
        }
        return 0x7b;
    case 0x7b:
        for (i = 0; i < 2; i++) {
            Ov002_DrawCards(DUEL.turnPlayer ^ i, 5);
        }
        return 0;
    default:
        return 0;
    }
}
