#include "../game/ov002_battle.h"

enum { TYPE_DINOSAUR = 9 };

extern u32 Card_GetType(int id);
extern int Ov002_IsZoneEmptyAndUsable(int player, int slot);

int Ov002_CanActivateSeismicShockwave(Ov002Effect *effect) {
    SlotDepartureEvent *details = &effect->departure;
    int slot;
    int freeZones;

    if (effect->event == EVENT_DESTROYED || effect->event == EVENT_SLOT_DEPARTURE) {
        if (details->controller == effect->player && !details->skipCheck &&
                details->countsAsDestroyed && details->destination == GRAVE) {
            if (Card_GetType(DUEL.records[details->copy].id) == TYPE_DINOSAUR) {
                freeZones = 0;
                for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
                    if (Ov002_IsZoneEmptyAndUsable(1 - effect->player, slot) != 0) {
                        freeZones++;
                    }
                }
                return freeZones >= 3;
            }
        }
    }
    return 0;
}
