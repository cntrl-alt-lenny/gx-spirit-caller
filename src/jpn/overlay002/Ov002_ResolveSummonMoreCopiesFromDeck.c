#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveSummonMoreCopiesFromDeck(Ov002Effect *effect) {
    int result, player, deckIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (!Ov002_CountFreeMonsterZones(effect->player)) {
            return 0;
        }
        if (!Ov002_CanSpecialSummon(effect->player)) {
            return 0;
        }
        result = Ov002_ListCards(effect->player, effect->id, 0);
        if (!result) {
            Ov002_ShowPrompt(effect->player, MSG_NO_DECK_TARGET);
            return 120;
        }
        Ov002_BeginEventGroup();
        DUEL.dialogResult = 1;
        return 126;
    case 127:
        if (!Ov002_CountFreeMonsterZones(effect->player) || !Ov002_ListCards(effect->player,
                effect->id, 0)) {
            return 125;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNoAboutCard(MSG_ASK_SUMMON_NAMED, effect->copy);
        }
        return 126;
    case 126:
        if (!DUEL.dialogResult) {
            return 125;
        }
        player = effect->player;
        deckIndex = Ov002_FindInDeckById(player, effect->id);
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[player & 1].deck[deckIndex], 1,
                0);
        return 127;
    case 125:
        Ov002_QueueDeckShuffle(effect->player);
        Ov002_EndEventGroup();
        return 0;
    case 120:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
