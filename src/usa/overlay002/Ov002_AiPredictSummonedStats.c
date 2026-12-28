#include "game/ov002_core.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_selection.h"
#include "game/ov002_decision_cards.h"

extern void Ov002_AiSaveMonsterRows(void *backup, int unusedPlayer);
extern void Ov002_AiRestoreMonsterRows(void *backup, int unusedPlayer);
extern int Ov002_AiSimulateSummon(int player, int id, u16 position, int tributeCount,
        u16 *tributes);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_GetSlotDefense(int player, int slot);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);

extern char gOv002_Duel_BattlePosition[];
extern char gOv002_Duel_SlotCounter[];

/* Fills the AI stats of a card as if summoned, by trying the summon and putting the board back.
 * Without a slot the printed values are used. */
void Ov002_AiPredictSummonedStats(int player, int id, int tributeCount, u16 *tributes,
        int *stats) {
    Ov002MonsterRow saved[2];
    int slot;

    Ov002_AiSaveMonsterRows(saved, player);
    slot = Ov002_AiSimulateSummon(player, id, 0, tributeCount, tributes);
    if (slot >= 0) {
        if (gOv002_Selection.flags & 1) {
            switch (id) {
            case 0x18b4:
                *(int *)(gOv002_Duel_SlotCounter + (player & 1) * sizeof(Ov002Player) + slot *
                        sizeof(Ov002Slot)) = gOv002_Selection.list[0] * 700;
                break;
            case UFOROID_FIGHTER: {
                int value = EFFECTS.summonValue6a8;
                if (value > 0xffff) {
                    value = 0xffff;
                }
                *(int *)(gOv002_Duel_SlotCounter + (player & 1) * sizeof(Ov002Player) + slot *
                        sizeof(Ov002Slot)) = value;
                break;
            }
            case CHIMERATECH_OVERDRAGON:
                *(int *)(gOv002_Duel_SlotCounter + (player & 1) * sizeof(Ov002Player) + slot *
                        sizeof(Ov002Slot)) = EFFECTS.summonValue6a4;
                break;
            }
        }
        Ov002_ComputeCardStats(player, slot, (Ov002CardStats *)stats);
        *(u16 *)(gOv002_Duel_BattlePosition + (player & 1) * sizeof(Ov002Player) + slot *
                sizeof(Ov002Slot)) = AI_DEFENCE_POSITION;
        stats[AI_STAT_DEFENCE] = Ov002_GetSlotDefense(player, slot);
    } else {
        stats[0] = id;
        stats[2] = Card_GetAttribute(id);
        stats[AI_STAT_LEVEL] = Card_GetLevel(id);
        stats[1] = Card_GetType(id);
        stats[AI_STAT_ATTACK] = Card_GetAttack(id);
        stats[AI_STAT_DEFENCE] = Card_GetDefence(id);
    }
    Ov002_AiRestoreMonsterRows(saved, player);
}
