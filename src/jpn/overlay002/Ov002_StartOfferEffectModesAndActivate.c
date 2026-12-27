#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char data_ov002_022cf098[], data_ov002_022cf09c[];
#define HAND_COUNT(p) (*(int *)(data_ov002_022cf098 + PLAYER_OFFSET(p)))
#define DECK_COUNT(p) (*(int *)(data_ov002_022cf09c + PLAYER_OFFSET(p)))

extern int Ov002_IsTriggerEventMissing(Ov002Effect *self);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Card_IsElementalOrDestinyHero(int id);
extern int Ov002_CountMonsters(int);
extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        int flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

int Ov002_StartOfferEffectModesAndActivate(Ov002Effect *effect, int unusedPrevious) {
    int flags;
    int text;

    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_IsTriggerEventMissing(effect)) {
            Ov002_ShowPrompt(effect->player, MSG_MISSED_TIMING);
            return -1;
        }
        flags = 4;
        switch (effect->id) {
        case THE_WINGED_DRAGON_OF_RA:
            if (Ov002_CountFittingSlots(effect)) {
                if (DUEL.players[effect->player & 1].lifePoints > 1000) {
                    flags |= 1;
                }
            }
            if (DUEL.players[effect->player & 1].lifePoints > 1) {
                flags |= 2;
            }
            break;
        case DON_ZALOOG:
            if (HAND_COUNT(1 - effect->player)) {
                flags |= 1;
            }
            if (DECK_COUNT(1 - effect->player)) {
                flags |= 2;
            }
            break;
        case CLIFF_THE_TRAP_REMOVER:
            if (Ov002_CountFittingSlots(effect)) {
                flags |= 1;
            }
            if (DECK_COUNT(1 - effect->player)) {
                flags |= 2;
            }
            break;
        case DARK_SCORPION_CHICK_THE_YELLOW:
            if (Ov002_CountFittingSlots(effect)) {
                flags |= 1;
            }
            if (DECK_COUNT(1 - effect->player)) {
                flags |= 2;
            }
            break;
        case DARK_SCORPION_GORG_THE_STRONG:
            if (Ov002_CountFittingSlots(effect)) {
                flags |= 1;
            }
            if (DECK_COUNT(1 - effect->player)) {
                flags |= 2;
            }
            break;
        case DARK_SCORPION_MEANAE_THE_THORN:
            if (DECK_COUNT(effect->player)) {
                flags |= 1;
            }
            if (Ov002_CountListableCards(effect->player, effect->id, 0)) {
                flags |= 2;
            }
            break;
        case ELEMENTAL_HERO_AIRMAN:
            if (Ov002_CountFaceUpMonstersWhere(effect->player,
                    Card_IsElementalOrDestinyHero) > 1) {
                if (Ov002_CountFittingSlots(effect)) {
                    flags |= 1;
                }
            }
            if (DECK_COUNT(effect->player)) {
                flags |= 2;
            }
            break;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            TURN.dialogResult = 2;
            switch (effect->id) {
            case DARK_SCORPION_MEANAE_THE_THORN:
                if (Ov002_CountListableCards(effect->player, effect->id, 1)) {
                    TURN.dialogResult = 0;
                } else if (flags & 2) {
                    TURN.dialogResult = 1;
                }
                break;
            case DON_ZALOOG:
                if (flags & 1) {
                    TURN.dialogResult = 0;
                } else if (flags & 2) {
                    TURN.dialogResult = 1;
                }
                break;
            case THE_WINGED_DRAGON_OF_RA:
                if ((flags & 2) && TURN.turnPlayer == effect->player &&
                        (u32)TURN.phase <= BATTLE_PHASE &&
                        Ov002_CountMonsters(1 - effect->player) == 0) {
                    TURN.dialogResult = 1;
                } else if ((flags & 1) && Ov002_CountFittingSlotsOf((int)effect, 1 -
                        effect->player)) {
                    TURN.dialogResult = 0;
                }
                break;
            case CLIFF_THE_TRAP_REMOVER:
            case DARK_SCORPION_GORG_THE_STRONG:
                if ((flags & 1) && Ov002_CountFittingSlotsOf((int)effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                } else if (flags & 2) {
                    TURN.dialogResult = 1;
                }
                break;
            case DARK_SCORPION_CHICK_THE_YELLOW:
                if (Ov002_CountFittingSlotsOf((int)effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                }
                break;
            case ELEMENTAL_HERO_AIRMAN:
                if ((flags & 2) && Ov002_CountListableCards(effect->player, effect->id, 0)) {
                    TURN.dialogResult = 1;
                }
                if ((flags & 1) && Ov002_CountFittingSlotsOf((int)effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                }
                break;
            }
        } else {
            text = Ov002_GetEffectOptionMessage(effect->id, 0);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, text,
                    Ov002_GetEffectOptionMessage(effect->id, 1), 0x1ac, 0, flags);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        effect->targets[2] = TURN.dialogResult + 1;
        Ov002_RequestShowSelection(1 - effect->player, effect->id, TURN.dialogResult);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (effect->targets[2] == 3) {
            return -1;
        }
        Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
        if (effect->id == THE_WINGED_DRAGON_OF_RA) {
            if (effect->targets[2] == 1) {
                Ov002_QueueLoseLifePointsAsCost(effect->player, 1000);
            }
            if (effect->targets[2] == 2) {
                effect->targets[0] = DUEL.players[effect->player & 1].lifePoints - 1;
                Ov002_QueueLoseLifePointsAsCost(effect->player, DUEL.players[effect->player &
                        1].lifePoints - 1);
            }
        }
        return 1;
    }
    return 0;
}
