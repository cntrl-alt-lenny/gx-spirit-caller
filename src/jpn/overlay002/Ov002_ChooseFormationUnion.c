#include "../game/ov002_effect_steps.h"

extern char *Card_GetName(int id);
extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

/* targets[2] holds the option. Option 2 takes one target. Options 1 and 3 are the two steps of
 * one choice: a first target while it is 1, then a second one while it is 3. */
int Ov002_ChooseFormationUnion(Ov002Effect *effect, Ov002Effect *previous) {
    char buf[0x100];

    switch (effect->targets[2]) {
    case 3:
    case 1:
        switch (EFFECTS.choiceState) {
        case 0:
        case 1:
            effect->targets[2] = 1;
            if (Ov002_ChooseFieldTarget(effect, previous) != 0) {
                EFFECTS.choiceState = 2;
            }
            return 0;
        case 2: {
            int target;
            int player, slot;
            char *name;
            effect->targets[2] = 3;
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                return Ov002_AiChooseEffectTarget(effect, previous, effect->id);
            }
            target = Ov002_GetTargetSlot(effect, 0);
            slot = (u8)((target & 0xffff) >> 8);
            player = target & 0xff;
            name = Card_GetName(Ov002_GetSlotCardId(player, slot));
            Ov002_FormatText(buf, 0x45, name);
            Ov002_ShowPrompt(effect->player, (int)buf);
            Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
            EFFECTS.choiceState++;
            return 0;
        }
        case 3:
            if (Ov002_IsTargetPicked() != 0) {
                Ov002_AddTarget(effect, DUEL.selectedPlayer,
                        DUEL.selectedArea + DUEL.selectedIndex);
                return 1;
            }
            EFFECTS.choiceState--;
            return 0;
        }
        break;
    case 2:
        return Ov002_ChooseFieldTarget(effect, previous);
    }
    return 1;
}
