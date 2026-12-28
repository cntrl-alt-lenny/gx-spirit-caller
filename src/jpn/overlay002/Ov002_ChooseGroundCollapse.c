#include "../game/ov002_effect_steps.h"

extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FitsFreeZoneExceptLast(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetZone(int player, int area);
extern void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value);

/* Two rounds of picking a free monster zone; each is shown and kept in the effect's choices. */
int Ov002_ChooseGroundCollapse(Ov002Effect *effect) {
    char text[0x100];

    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_FormatDialogNumber(text, (const char *)0x9b, 2);
        Ov002_ShowPrompt(effect->player, (int)text);
        /* fall through */
    case 2:
        Ov002_StartKind10SlotSelection(effect->player, effect->id, Ov002_FitsFreeZoneExceptLast);
        EFFECTS.choiceState++;
        return 0;

    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;

            Ov002_QueueShowTargetZone(player, slot);
            Ov002_AppendEffectChoice(effect, (u8)player | ((u8)slot << 8));
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;

    default:
        return 1;
    }
}
