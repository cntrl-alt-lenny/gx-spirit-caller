#include "game/ov002_areas.h"

extern int gOv002_Battle[];
extern char gOv002_SavedBattleSlots[];
extern char gOv002_SavedTargetSlot[];
extern char gOv002_Duel[];
extern unsigned int data_ov002_022d008c[];
extern void *Ov002_GetCardWord(int player, int area, int index);
struct Ov002CardWord;
extern int Ov002_RemoveExtraDeckCardByWord(int player, struct Ov002CardWord *value);
extern int Ov002_RemoveDeckCardByWord(int player, struct Ov002CardWord *value);
extern int Ov002_RemoveLastGraveCardByWord(int player, struct Ov002CardWord *word);
extern int Ov002_RemoveRemovedCardByWord(int player, struct Ov002CardWord *card);
extern int Ov002_RemoveFromHand(int player, struct Ov002CardWord *value);
extern void Ov002_ClearEffectsReferringToCopy(struct Ov002CardWord *card);
extern void Ov002_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot);
extern void Ov002_ClearSlotAndEffects(void *p);

void Ov002_RemoveCardAt(int player, int kind, int extra) {
    struct Ov002CardWord *p = Ov002_GetCardWord(player, kind, extra);
    int sum;
    switch (kind) {
    case EXTRA_DECK:
        Ov002_RemoveExtraDeckCardByWord(player, p);
        return;
    case DECK:
        Ov002_RemoveDeckCardByWord(player, p);
        return;
    case GRAVE:
        Ov002_RemoveLastGraveCardByWord(player, p);
        Ov002_ClearEffectsReferringToCopy(p);
        return;
    case REMOVED:
        Ov002_RemoveRemovedCardByWord(player, p);
        Ov002_ClearEffectsReferringToCopy(p);
        return;
    case HAND:
        Ov002_RemoveFromHand(player, p);
        return;
    }
    sum = kind + extra;
    if (sum > FIELD_SLOT) {
        Ov002_ClearSlotAndEffects(player == gOv002_Battle[0] && kind == gOv002_Battle[7] ? gOv002_SavedBattleSlots : gOv002_SavedTargetSlot);
    } else {
        Ov002_RemoveLinksFromSlot(player, sum);
        Ov002_ClearSlotAndEffects(gOv002_Duel + (player & 1) * 0x868 + 0x30 + sum * 0x14);
        data_ov002_022d008c[0x35] &= ~(1 << (extra + (kind + (player << 4))));
    }
}

