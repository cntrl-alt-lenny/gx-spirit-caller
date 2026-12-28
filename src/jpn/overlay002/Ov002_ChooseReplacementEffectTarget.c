#include "../game/ov002_effect_steps.h"

extern char *Card_GetName(int id);
extern int Ov002_FitsAlternateMonsterTarget(Ov002Effect *effect, int, int);
extern int Ov002_FitsSameSideAlternateMonster(Ov002Effect *effect, int, int);
extern int Ov002_FitsAlternateSpellOrTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

int Ov002_ChooseReplacementEffectTarget(Ov002Effect *effect, Ov002Effect *previous) {
    int callback;
    char buffer[256];

    switch (effect->id) {
    case FAIRYS_HAND_MIRROR:
        callback = (int)Ov002_FitsAlternateMonsterTarget;
        break;
    case SHIFT:
        callback = (int)Ov002_FitsSameSideAlternateMonster;
        break;
    case FIENDS_HAND_MIRROR:
        callback = (int)Ov002_FitsAlternateSpellOrTrap;
        break;
    }
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_FormatText(buffer, 0x8a, Card_GetName(previous->id));
        Ov002_ShowPrompt(effect->player, (int)buffer);
        EFFECTS.effect = previous;
        Ov002_StartSlotSelection(effect->player, effect->id, callback);
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        } else {
            EFFECTS.choiceState--;
            return 0;
        }
    case 2:
        EFFECTS.effect = effect;
        return 1;
    }
    return 0;
}
