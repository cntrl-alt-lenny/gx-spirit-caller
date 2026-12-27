#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_FindInDeckById(int player, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_LacksPlayerEffect1A1B(int);
extern int Ov002_CanSpecialSummon(int);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveSummonCopiesAfterLifeChange(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        switch (effect->id) {
        case GIANT_GERM:
            Ov002_DealEffectDamage(effect, 1 - effect->player, 500);
            break;
        case NIMBLE_MOMONGA:
            Ov002_QueueGainLifePoints(effect->player, 1000);
            break;
        }
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = 0;
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (effect->id == NIMBLE_MOMONGA || effect->id == 0x136a) {
            if (Ov002_LacksPlayerEffect1A1B(effect->player) == 0) {
                return 0;
            }
        }
        if (Ov002_ListCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    case 0x7e:
        if (Ov002_CountFreeMonsterZones(effect->player) == 0 || Ov002_ListCards(effect->player,
                effect->id, 0) == 0) {
            return 0x64;
        }
        if (effect->id == 0x136a && EFFECTS.targetIndex != 0) {
            return 0x64;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            switch (effect->id) {
            case GIANT_GERM:
                Ov002_AskYesNoAboutCard(MSG_ASK_SUMMON_NAMED, effect->copy);
                break;
            case NIMBLE_MOMONGA:
            case 0x136a:
                Ov002_AskYesNoAboutCard(MSG_ASK_SET, effect->copy);
                break;
            }
        }
        return 0x7d;
    case 0x7d:
        if (DUEL.dialogResult == 0) {
            return 0x64;
        }
        if (EFFECTS.targetIndex++== 0) {
            func_ov002_021e2a4c();
        }
        switch (effect->id) {
        case GIANT_GERM: {
            int side = effect->player;
            int index = Ov002_FindInDeckById(side, effect->id);
            func_ov002_0227ab74(side, &DUEL.players[side & 1].deck[index], 1, 0, 0);
            break;
        }
        case NIMBLE_MOMONGA:
        case 0x136a: {
            int side = effect->player;
            int index = Ov002_FindInDeckById(side, effect->id);
            func_ov002_0227ab74(side, &DUEL.players[side & 1].deck[index], 0, 1, 0);
            break;
        }
        }
        return 0x7e;
    case 0x64:
        Ov002_QueueDeckShuffle(effect->player);
        if (EFFECTS.targetIndex != 0) {
            func_ov002_021e2b6c();
        }
        return 0;
    default:
        return 0;
    }
}
