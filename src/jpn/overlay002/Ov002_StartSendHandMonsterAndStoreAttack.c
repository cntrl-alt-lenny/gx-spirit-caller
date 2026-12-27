#include "../game/ov002_effect_steps.h"

extern void func_ov002_021d7b50(int, int);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern int Card_GetAttack(u32 id);
extern int Ov002_FilterHandMonsterByTargetAttack(u32 player, int kind, int idx);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(u32, int, int));

int Ov002_StartSendHandMonsterAndStoreAttack(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, 2, Ov002_FilterHandMonsterByTargetAttack);
        } else {
            func_ov002_02259204((int)Ov002_FilterHandMonsterByTargetAttack);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int idx = DUEL.selectedIndex;
            func_ov002_021d7b50(player, idx);
            effect->targets[2] = Card_GetAttack(DUEL.players[(u32)player & 1].hand[idx].id);
            return 1;
        }
        EFFECTS.startState--;
        return 0;
    }
    return 0;
}
