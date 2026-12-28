#include "../game/ov002_records.h"
#include "../game/ov002_turn.h"

extern int Card_HasSameName(int first, int second);
extern int Card_IsToken(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);

void Ov002_UpdateFieldRecords(void) {
    int cards[MONSTER_SLOTS];
    int count = 0;
    int unusable = 0;
    int i, j;
    int matching;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        int found = Ov002_GetSlotCardId(DUEL_INFO.localPlayer, i);
        if (found != 0) {
            cards[count++] = found;
            Ov002_UpdateDuelRecordMax(
                    RECORD_PEAK_ATTACK, Ov002_GetSlotAttack(DUEL_INFO.localPlayer, i));
        }
        if (Ov002_IsZoneUsable(DUEL_INFO.localPlayer ^ 1, i) == 0) {
            unusable++;
        }
    }
    if (count >= 3) {
        for (i = 0; i <= count - 3; i++) {
            if (Card_IsToken(cards[i]) == 0) {
                matching = 0;
                for (j = i + 1; j < count; j++) {
                    if (Card_HasSameName(cards[i], cards[j]) != 0) {
                        matching++;
                    }
                }
                if (matching >= 2) {
                    Ov002_SetDuelRecord(RECORD_THREE_SAME_NAME, 1);
                }
            }
        }
    }
    if (count == MONSTER_SLOTS) {
        Ov002_SetDuelRecord(RECORD_FULL_MONSTER_ROW, 1);
    }
    if (unusable == MONSTER_SLOTS) {
        Ov002_SetDuelRecord(RECORD_OPPOSING_ZONES_UNUSABLE, 1);
    }
}
