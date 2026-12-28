#include "../game/ov002_summon.h"
#include "../game/ov002_prompt.h"

enum { SCREEN_PICK_TRIBUTE = 0x28 };
extern const int gOv002_ValkyrionTributeCards[];
/* Interior label at SUMMON.refs. */
extern u16 gOv002_Selection_TributeCopies[];

extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern void Ov002_TributeHandCard(int player, int index, int flag);
extern int Ov002_TributeOwnSlots(int player, int mask);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterValkyrionTheMagnaWarriorTribute(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

extern void Ov002_FormatText(char *destination, int format, const char *replacement);

/* Hand tributes use the copy's current index. Field tributes are queued together. */
int Ov002_TributeForValkyrionTheMagnaWarrior(void) {
    char text[256];
    switch (SUMMON.phase) {
    case 0:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(
                    SUMMON.player, SUMMON.card, Ov002_FilterValkyrionTheMagnaWarriorTribute);
        } else {
            Ov002_FormatText(text, 0xd3, Card_GetName(gOv002_ValkyrionTributeCards[SUMMON.count]));
            Ov002_ShowPrompt(SUMMON.player, (int)text);
            Ov002_StartKind7LocalSelection(Ov002_FilterValkyrionTheMagnaWarriorTribute);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            gOv002_Selection_TributeCopies[SUMMON.count] = TURN.selectedCopy;
            Ov002_StartScreenCommand(
                    SCREEN_PICK_TRIBUTE, TURN.selectedPlayer, TURN.selectedArea, TURN.selectedCopy);
            if (++SUMMON.count < 3) {
                gOv002_Summon_Phase.phase--;
                return 0;
            }
            gOv002_Summon_Phase.phase++;
            return 0;
        }
        gOv002_Summon_Phase.phase--;
        return 0;
    case 2: {
        int i;
        int tributeMask = 0;
        for (i = 0; i < SUMMON.count; i++) {
            int location = Ov002_FindCard(SUMMON.refs[i]);
            u8 slot = (u16)location >> 8;
            if (slot <= FIELD_SLOT) {
                tributeMask |= 1 << (slot + ((u8)location << 4));
            } else {
                Ov002_TributeHandCard((u8)location, (u16)((u32)location >> 16), 0);
            }
        }
        Ov002_TributeOwnSlots(SUMMON.player, tributeMask);
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 3:
        SUMMON.count = 0;
        return 1;
    }
    return 0;
}
