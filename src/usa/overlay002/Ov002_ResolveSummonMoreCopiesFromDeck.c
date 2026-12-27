#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_FindInDeckById(int player, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CanSpecialSummon(int);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonMoreCopiesFromDeck(Ov002Effect *effect) {
    int result, player, idx;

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
        func_ov002_021e2a4c();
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
        idx = Ov002_FindInDeckById(player, effect->id);
        func_ov002_0227acc8(player, &DUEL.players[player & 1].deck[idx], 1, 0);
        return 127;
    case 125:
        Ov002_QueueDeckShuffle(effect->player);
        func_ov002_021e2b6c();
        return 0;
    case 120:
        func_ov002_0226af64(1 - effect->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
