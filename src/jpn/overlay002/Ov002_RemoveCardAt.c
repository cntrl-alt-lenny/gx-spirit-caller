#include "game/ov002_areas.h"

extern int gOv002_Battle[];
extern char gOv002_SavedBattleSlots[];
extern char gOv002_SavedTargetSlot[];
extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022d008c[];
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int func_ov002_021ba444(int player, int *value);
extern int Ov002_RemoveDeckCardByWord(int player, int *value);
extern int func_ov002_021c2af4(int player, int *arg1);
extern int func_ov002_021c3070(int player, int *card);
extern int func_ov002_021c3714(int player, int *value);
extern void Ov002_ClearEffectsReferringToCopy(void *card);
extern void Ov002_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot);
extern void func_ov002_021ba908(void *p);

void Ov002_RemoveCardAt(int player, int kind, int extra) {
    void *p = Ov002_GetCardWord(player, kind, extra);
    int sum;
    switch (kind) {
    case EXTRA_DECK:
        func_ov002_021ba444(player, p);
        return;
    case DECK:
        Ov002_RemoveDeckCardByWord(player, p);
        return;
    case GRAVE:
        func_ov002_021c2af4(player, p);
        Ov002_ClearEffectsReferringToCopy(p);
        return;
    case REMOVED:
        func_ov002_021c3070(player, p);
        Ov002_ClearEffectsReferringToCopy(p);
        return;
    case HAND:
        func_ov002_021c3714(player, p);
        return;
    }
    sum = kind + extra;
    if (sum > FIELD_SLOT) {
        func_ov002_021ba908(player == gOv002_Battle[0] && kind == gOv002_Battle[7] ? gOv002_SavedBattleSlots : gOv002_SavedTargetSlot);
    } else {
        Ov002_RemoveLinksFromSlot(player, sum);
        func_ov002_021ba908(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + sum * 0x14);
        data_ov002_022d008c[0x35] &= ~(1 << (extra + (kind + (player << 4))));
    }
}
