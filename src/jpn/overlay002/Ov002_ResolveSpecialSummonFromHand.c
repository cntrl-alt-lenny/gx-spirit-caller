#include "../game/ov002_effect_steps.h"

extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_AskYesNo(int text);
extern int Ov002_FindFreeMonsterZone(int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, int context);
extern int Ov002_GetOwnListableHandAction(int, int, int);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int, int, int));
extern void Ov002_FormatText(char *destination, const char *format, const char *replacement);

int Ov002_ResolveSpecialSummonFromHand(Ov002Effect *effect, int previous) {
    int player = effect->player ^ effect->swapPlayer;
    int limit = 1;
    char prompt[0x100];

    switch (effect->id) {
    case THE_FLUTE_OF_SUMMONING_DRAGON:
        limit = 2;
        break;
    case 0x16fd:
        limit = 5;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int result;
        EFFECTS.targetIndex = 0;
        result = Ov002_CanActivateSummonFromHandList(effect, previous);
        if (!result) {
            return 0;
        }
        func_ov002_021e2a4c();
        return 127;
    }
    case 127:
        if (!Ov002_CanActivateSummonFromHandList(effect, previous)) {
            return 100;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else if (EFFECTS.targetIndex == 0) {
            int type = 0;
            int attribute = 0;
            switch (effect->id) {
            case PINCH_HOPPER:
                type = 10;
                break;
            case THE_FLUTE_OF_SUMMONING_DRAGON:
                type = 1;
                break;
            case CALL_OF_THE_MUMMY:
                type = 2;
                break;
            case HIDDEN_SOLDIERS:
                attribute = 2;
                break;
            case 0x16f6:
                type = 4;
                break;
            case ULTRA_EVOLUTION_PILL:
                type = 9;
                break;
            case 0x1879:
                type = 1;
                break;
            case MAGNET_CIRCLE_LV2:
                type = 7;
                break;
            case 0x1a2b:
            case 0x1a2c:
            case 0x1a2d:
            case 0x1a2e:
                attribute = Card_GetAttribute(effect->id);
                break;
            case CELESTIAL_TRANSFORMATION:
                type = 17;
                break;
            case HUNTING_INSTINCT:
                type = 9;
                break;
            }
            if (type || attribute) {
                if (type) {
                    Ov002_FormatText(prompt, (const char *)MSG_CHOOSE_TYPED_SUMMON,
                            Card_GetTypeName(type));
                }
                if (attribute) {
                    Ov002_FormatText(prompt, (const char *)MSG_CHOOSE_TYPED_SUMMON,
                            Card_GetAttributeName(attribute));
                }
                Ov002_ShowPrompt(effect->player, (int)prompt);
            } else {
                Ov002_ShowPrompt(player, MSG_SUMMON_FROM_HAND);
            }
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(MSG_SUMMON_ANOTHER);
        }
        return 126;
    case 126:
        if (!DUEL.dialogResult) {
            return 100;
        }
        if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
        }
        return 125;
    case 125:
        if (Ov002_IsTargetPicked()) {
            int handIndex = DUEL.selectedIndex;
            int summonFlags = 0;
            Ov002CardWord *cards;
            if (effect->id == CONTRACT_WITH_EXODIA) {
                summonFlags = 1;
            }
            /* This step reuses the die counter to store the free monster zone. */
            EFFECTS.dieAttempt = Ov002_FindFreeMonsterZone(player);
            cards = DUEL.players[player & 1].hand;
            func_ov002_0227acc8(player, &cards[handIndex], 1, (u16)summonFlags |
                    ((unsigned)effect->id << 16));
            if (++EFFECTS.targetIndex >= limit) {
                return 100;
            }
        }
        return 127;
    case 100:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
