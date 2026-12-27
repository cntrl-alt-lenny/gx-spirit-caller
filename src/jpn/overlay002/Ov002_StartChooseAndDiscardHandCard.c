#include "../game/ov002_effect_steps.h"

extern int Ov002_GetOwnListableHandAction(int, int, int);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int, int, int));
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d792c(int, int);
extern int func_ov002_021c37e4(int side, int copy);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_StartMarkOncePerTurn(void *effect, int);

int Ov002_StartChooseAndDiscardHandCard(Ov002Effect *effect, int previous) {
    switch (EFFECTS.startState) {
    case 0:
        if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
            EFFECTS.startState = 2;
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_DISCARD_MONSTER);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, 2, Ov002_GetOwnListableHandAction);
        } else {
            func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int side = TURN.selectedPlayer;
            int index = TURN.selectedIndex;
            func_ov002_021d792c(side, index);
            if (effect->id != VAMPIRE_GENESIS) {
                if (effect->id == DOUBLE_ATTACK) {
                    Ov002CardWord *card = &DUEL.players[(u32)side & 1].hand[index];
                    effect->targets[2] = func_ov002_021c37e4(side, COPY_AT(card));
                }
            } else {
                effect->targets[2] = Card_GetLevel(DUEL.players[(u32)side & 1].hand[index].id);
            }
            EFFECTS.startState++;
            return 0;
        }
        EFFECTS.startState--;
        return 0;
    case 2:
        if (effect->id == ABYSS_SOLDIER || effect->id == VAMPIRE_GENESIS) {
            Ov002_StartMarkOncePerTurn(effect, previous);
        }
        return 1;
    default:
        return 0;
    }
}
