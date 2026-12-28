#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);

/* Shows the player the top card of the deck. If there is another card, they may send the top one to
 * the bottom. The computer keeps it if the deck of player (id & 1) has a monster on top, whoever
 * plays. targetIndex holds the choice: 0 keeps the card. */
int Ov002_ResolveInspectAndReorderDeckTop(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.players[effect->player & 1].deckCount == 0) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == 0) {
            Ov002_OpenCardList(effect->player, 5, effect->id, 0);
        }
        return 0x7f;
    case 0x7f:
        if (DUEL.players[effect->player & 1].deckCount < 2) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            /* The original takes the deck from the card id here, not from the player. */
            DUEL.dialogResult = Card_IsMonster(DUEL.players[effect->id & 1].deck[0].id) == 0;
        } else {
            Ov002_AskFromFourOptions(0x126, 0x1b6, 0x1b7, 0, 0, 15);
        }
        return 0x7e;
    case 0x7e:
        EFFECTS.targetIndex = DUEL.dialogResult;
        Ov002_RequestShowSelection(1 - effect->player, effect->id, DUEL.dialogResult);
        return 0x7d;
    case 0x7d:
        if (EFFECTS.targetIndex != 0) {
            u32 player = effect->player;
            u32 playerBit = player ? DUEL_CMD_PLAYER_BIT : 0;
            Ov002CardWord *card = DUEL.players[player & 1].deck;

            Ov002_QueueCommand((u16)(DUEL_CMD_REORDER_DECK_CARD | playerBit), DECK,
                    (u16)COPY_AT(card), 1);
        }
        return 0;
    default:
        return 0;
    }
}
