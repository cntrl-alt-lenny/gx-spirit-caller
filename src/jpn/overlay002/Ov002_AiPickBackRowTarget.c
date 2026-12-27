#include "../game/ov002_ai.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern unsigned int Card_GetIcon(int id);

int Ov002_AiPickBackRowTarget(int player, unsigned int mask) {
    int candidates[FIELD_SLOT + 1];
    int i, shift, swap, slot;
    int count = 0;
    char *entry;

    shift = (player << 4) + FIRST_BACK_ROW;
    for (i = FIRST_BACK_ROW; i <= FIELD_SLOT; i++) {
        if (mask & (1u << shift)) {
            candidates[count] = i;
            count++;
        }
        shift++;
    }
    /* Shuffle first so equal choices do not favour a particular slot. */
    for (i = count - 1; i > 0; i--) {
        int random = Ov002_Random(i + 1);
        swap = candidates[i];
        candidates[i] = candidates[random];
        candidates[random] = swap;
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        entry = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + slot * sizeof(Ov002Slot);
        if (((*(unsigned int *)(entry + 0x40) >> 1) | (*(unsigned int *)(entry + 0x40) >> 2)) & 1) {
            int icon = Card_GetIcon(((Ov002Slot *)(entry + 0x30))->card.id);
            switch (icon) {
            case 2:
            case 3:
            case 4:
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        entry = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + slot * sizeof(Ov002Slot);
        if (*(unsigned short *)(entry + 0x38) != 0) {
            if (!(((*(unsigned int *)(entry + 0x40) >> 1) | (*(unsigned int *)(entry + 0x40) >>
                    2)) & 1)) {
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        entry = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + slot * sizeof(Ov002Slot);
        if (*(unsigned short *)(entry + 0x38) == 0) {
            if (((*(unsigned int *)(entry + 0x40) >> 20) & 1)) {
                return slot;
            }
        }
    }
    for (i = 0; i < count; i++) {
        slot = candidates[i];
        entry = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + slot * sizeof(Ov002Slot);
        if (*(unsigned short *)(entry + 0x38) == 0) {
            return slot;
        }
    }
    if (count <= 0) {
        return -1;
    }
    return candidates[Ov002_Random(count)];
}
