#include "../game/ov002_summon.h"

enum { NORMAL_SUMMON_MASK = 0x10, SET_MONSTER_MASK = 0x40 };
enum { ANCIENT_GEAR_FACTORY = 0x19ad };

extern char *Card_GetName(int id);
extern int Card_IsAncientGear(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_FindCopyByCardId(int a, unsigned int b);
extern int Ov002_CountFreeMonsterZones(int player);
extern void Ov002_TributeOwnSlot(int a, int b);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);
extern int Ov002_FilterAncientGearCastle(int player, int area, int index);
extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

int Ov002_OfferAncientGearCastle(void) {
    char message[256];
    int actionMask;
    switch (SUMMON.phase) {
    case 0:
        actionMask = SUMMON.position ? SET_MONSTER_MASK : NORMAL_SUMMON_MASK;
        if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                  SUMMON.player, SUMMON.copy, 2, SUMMON.option)) > 0) {
            if ((actionMask & Ov002_GetNormalSummonOrSetMaskByMode(
                                      SUMMON.player, SUMMON.copy, 0, SUMMON.option)) > 0) {
                if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                    DUEL.dialogResult = 1;
                } else {
                    Ov002_AskYesNoAboutCard(
                            0xfa, Ov002_FindCopyByCardId(SUMMON.player, ANCIENT_GEAR_CASTLE));
                }
            } else {
                DUEL.dialogResult = 1;
            }
        } else {
            DUEL.dialogResult = 0;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (!DUEL.dialogResult) {
            if (!SUMMON.position && Card_IsAncientGear(SUMMON.card) &&
                    Ov002_SlotHasEffectValue(
                            SUMMON.player, PLAYER_EFFECTS, ANCIENT_GEAR_FACTORY, SUMMON.copy) &&
                    Ov002_CountFreeMonsterZones(SUMMON.player)) {
                SUMMON.count = 0;
                return 1;
            }
            SUMMON.phase = 0;
            break;
        }
        Ov002_FormatText(message, 0x13, Card_GetName(ANCIENT_GEAR_CASTLE));
        Ov002_ShowPrompt(SUMMON.player, (int)message);
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(SUMMON.player, 1, Ov002_FilterAncientGearCastle);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterAncientGearCastle);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2: {
        int player;
        int slot;
        Ov002Slot *slots;
        if (!Ov002_IsTargetPicked()) {
            return -1;
        }
        player = DUEL.selectedPlayer;
        slot = DUEL.selectedArea + DUEL.selectedIndex;
        slots = DUEL.players[player & 1].slots;
        Ov002_QueueCardActivation(player, slot, COPY(slots[slot].card));
        Ov002_TributeOwnSlot(player, slot);
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 3:
        SUMMON.count = 0;
        SUMMON.savedCard = ANCIENT_GEAR_CASTLE;
        return 1;
    }
    return Ov002_ChooseSummonTributes();
}
