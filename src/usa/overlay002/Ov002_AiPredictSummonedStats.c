#include "../game/ov002_prediction.h"
#include "../game/ov002_selection.h"
#include "game/ov002_decision_cards.h"

extern void Ov002_AiSaveMonsterRows(void *backup, int);
extern void Ov002_AiRestoreMonsterRows(void *backup, int);
extern int Ov002_AiSimulateSummon(int player, int id, int position, int tributeCount,
        void *tributes);
extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);
extern int Ov002_GetSlotDefense(int, int);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);

extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c8[];

void Ov002_AiPredictSummonedStats(int player, int id, int tributeCount, void *tributes,
        int *stats) {
    Ov002MonsterRow saved[2];
    int slot;

    Ov002_AiSaveMonsterRows(saved, player);
    slot = Ov002_AiSimulateSummon(player, id, 0, tributeCount, tributes);
    if (slot >= 0) {
        if (data_ov002_022cd220.flags & 1) {
            switch (id) {
            case 0x18b4:
                *(int *)(data_ov002_022cf0c8 + (player & 1) * sizeof(Ov002Player) + slot *
                        sizeof(Ov002Slot)) = data_ov002_022cd220.list[0] * 700;
                break;
            case UFOROID_FIGHTER: {
                int value = EFFECTS.summonValue6a8;
                if (value > 0xffff) {
                    value = 0xffff;
                }
                *(int *)(data_ov002_022cf0c8 + (player & 1) * sizeof(Ov002Player) + slot *
                        sizeof(Ov002Slot)) = value;
                break;
            }
            case CHIMERATECH_OVERDRAGON:
                *(int *)(data_ov002_022cf0c8 + (player & 1) * sizeof(Ov002Player) + slot *
                        sizeof(Ov002Slot)) = EFFECTS.summonValue6a4;
                break;
            }
        }
        Ov002_ComputeCardStats(player, slot, stats);
        *(unsigned short *)(data_ov002_022cf0c2 + (player & 1) * sizeof(Ov002Player) + slot *
                sizeof(Ov002Slot)) = 1;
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
