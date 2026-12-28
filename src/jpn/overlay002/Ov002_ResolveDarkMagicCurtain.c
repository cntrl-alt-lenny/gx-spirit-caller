#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonExceptSource(int player, int sourceId);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Summons the first listed card. If the deck has none, the other player is shown the deck. Unless
 * the event is 35, bit 16 of the player's flags must be clear. */
int Ov002_ResolveDarkMagicCurtain(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummonExceptSource(effect->player, effect->id) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
            if ((SLOT(effect->player, PLAYER_EFFECTS).flags >> 16) & 1) {
                return 0;
            }
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) != 0) {
            return 0x7f;
        }
        Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
        return 0x7e;
    case 0x7f:
        Ov002_StartSpecialSummonAskPosition(effect->player, LIST_CARDS, 1, 0);
        return 0x7d;
    case 0x7e:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(effect->player);
        return 0x7c;
    }
    return 0;
}
