#include "../game/ov002_effects.h"
#include "../game/ov002_chain.h"

struct Pair {
    int first, second;
};
struct Pairs {
    struct Pair byPlayer[2];
};
struct Word {
    u32 copy : 9;
    u32 side : 1;
    u32 pad : 5;
    u32 active : 1;
    u32 rest : 16;
};
extern const struct Pairs gOv002_PairedEventsInit;
extern struct Word gOv002_Chain_EventDetails[];
extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern u32 Ov002_IsEffectCopyQueued(u32 player, u32 slot, u32 copy);

int Ov002_Trigger17C9ForPairedEvents(void) {
    struct Pairs pairs = gOv002_PairedEventsInit;
    u32 eventIndex;
    int side;
    for (eventIndex = 0; eventIndex < EFFECTS.eventCount; eventIndex++) {
        if (EFFECTS.events[eventIndex] == 0x1b && gOv002_Chain_EventDetails[eventIndex].active) {
            u32 id = DUEL.records[gOv002_Chain_EventDetails[eventIndex].copy].id;
            switch (id) {
            case 0x17c7:
                pairs.byPlayer[gOv002_Chain_EventDetails[eventIndex].side].first = eventIndex;
                break;
            case 0x17c8:
                pairs.byPlayer[gOv002_Chain_EventDetails[eventIndex].side].second = eventIndex;
                break;
            }
        }
    }
    for (side = 0; side < 2; side++) {
        if (pairs.byPlayer[side].first >= 0 && pairs.byPlayer[side].second >= 0) {
            if (Ov002_FindInHandById(side, 0x17c9) >= 0 ||
                    Ov002_FindInDeckById(side, 0x17c9) >= 0) {
                if (Ov002_IsEffectCopyQueued(
                            side, NO_EFFECT_SLOT, Ov002_FindCopyByCardId(side, 0x17c9)) == 0) {
                    if (Ov002_TryTriggerEffect(
                                (((u32)side << 31) & 0x80000000) |
                                        (((u32)EFFECTS.events[pairs.byPlayer[side].first] << 25) &
                                                0x7e000000) |
                                        (0x500000 | 0x17c9),
                                0, EFFECTS.details[pairs.byPlayer[side].first])) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
