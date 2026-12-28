#include "game/ov002_ai_filter.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_list.h"

/* The second phase byte counts remaining field picks or the current list order. */
typedef struct {
    u32 phase : 8, count : 8, : 16;
} RemovalStep;
#define REMOVAL (*(RemovalStep *)&gOv002_Summon_Phase)

extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartKind9CardSelection(int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetSummonRemovalCountPerPass(int cardId);
extern int Ov002_FilterSummonRemovalMonster(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);

/* part2 selects the pass for monsters that need one material of each attribute. */
int Ov002_RemoveSummonMaterials(void) {
    char message[256];
    char format[256];
    char *materialName;
    int required;
    switch (SUMMON.phase) {
    case 0:
        Ov002_BeginEventGroup();
    case 4:
        required = Ov002_GetSummonRemovalCountPerPass(SUMMON.card);
        switch (SUMMON.card) {
        case DARK_NECROFEAR:
        case 0x18b4:
        case 0x19ca:
            materialName = Card_GetTypeName(Card_GetType(SUMMON.card));
            break;
        case CHAOS_SORCERER:
        case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
        case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
            materialName = Card_GetAttributeName(SUMMON.part2 ? ATTR_DARK : ATTR_LIGHT);
            break;
        default:
            materialName = Card_GetAttributeName(Card_GetAttribute(SUMMON.card));
            break;
        }
        SUMMON.part1 = required;
        if (Ov002_SlotHasEffect(SUMMON.player, PLAYER_EFFECTS, 0x14a0)) {
            if (required >= 2) {
                Ov002_FormatText(format, 0xd6, materialName);
                Ov002_FormatDialogNumber(message, format, required);
            } else {
                Ov002_FormatText(message, 0xd8, materialName);
            }
            SUMMON.phase = 5;
        } else {
            if (required >= 2) {
                Ov002_FormatText(format, 0xd7, materialName);
                Ov002_FormatDialogNumber(message, format, required);
            } else {
                Ov002_FormatText(message, 0xd9, materialName);
            }
            SUMMON.phase = 1;
        }
        if (PLAYER_TYPE[SUMMON.player] == 0) {
            Ov002_ShowPrompt(SUMMON.player, (int)message);
        }
        return 0;
    case 1:
        switch (SUMMON.card) {
        case 0x18b4:
            Ov002_OpenCardList(SUMMON.player, LIST_ADJUSTED_ALL, SUMMON.card, SUMMON.part2);
            break;
        default:
            Ov002_OpenCardList(SUMMON.player,
                    (SUMMON.part1 < 0x20 ? SUMMON.part1 : 0x20) + LIST_CHOOSE_ONE, SUMMON.card,
                    SUMMON.part2);
        }
        gOv002_Summon_Phase.phase++;
        SUMMON.part1 = 0;
        return 0;
    case 2:
        REMOVAL.count++;
        if (DUEL.dialogResult >= SUMMON.part1) {
            Ov002_QueueRemoveFromPlayByGraveCopy(
                    SUMMON.player, Ov002_GetListCardByOrder(SUMMON.part1), 0);
            return 0;
        } else {
            gOv002_Summon_Phase.phase++;
        }
        return 0;
    case 3:
        switch (SUMMON.card) {
        case CHAOS_SORCERER:
        case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
        case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
            if (SUMMON.part2++ == 0) {
                SUMMON.phase = 4;
                return 0;
            }
            break;
        case 0x18b4:
            SUMMON.list[0] = DUEL.dialogResult;
            break;
        }
        Ov002_EndEventGroup();
        SUMMON.count = 0;
        return 1;
    case 5:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, SUMMON.card, Ov002_FilterSummonRemovalMonster);
        } else {
            Ov002_StartKind9CardSelection((int)Ov002_FilterSummonRemovalMonster);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 6:
        if (Ov002_IsTargetPicked()) {
            Ov002_RemoveOwnSlotFromPlay(DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex, 0);
            REMOVAL.count--;
            if (SUMMON.part1 == 0) {
                SUMMON.phase = 3;
                return 0;
            }
        }
        gOv002_Summon_Phase.phase--;
        return 0;
    }
    return 0;
}
