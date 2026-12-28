#include "../game/ov002_effect_steps.h"

extern int gOv002_ThreeNamedCardIds[]; /* the three card ids, in the order they are asked for */
extern char *Card_GetName(int id);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);

/* The player picks the three named cards one after the other, then all three go to the grave.
 * unk7 counts the picks and targets[0] has a bit for each picked slot. A missed pick starts over. */
int Ov002_StartSelectAndSendThreeNamedCards(Ov002Effect *effect) {
    char message[256];

    switch (EFFECTS.startState) {
    case 0:
        effect->unk7 = 0;
        effect->targets[0] = 0;
        EFFECTS.startState++;
        /* fall through */
    case 1:
        Ov002_FormatText(message, 0x143, Card_GetName(gOv002_ThreeNamedCardIds[effect->unk7]));
        Ov002_ShowPrompt(effect->player, (int)message);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            effect->targets[0] |= 1 << (TURN.selectedArea + TURN.selectedIndex);
            effect->unk7++;
            if (effect->unk7 < 3) {
                EFFECTS.startState--;
                return 0;
            } else {
                EFFECTS.startState++;
                return 0;
            }
        }
        EFFECTS.startState = 0;
        return 0;
    case 3:
        Ov002_SendSlotsWithoutSourceId((u16 *)effect,
                effect->targets[0] << (effect->player * 16));
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
