#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

enum { ARMED_DRAGON_LV3 = 0x17d9 };

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_TriggerStandbyLevelUpEffects(u32 turnPlayer) {
    u32 slot = DUEL.scanIndex;
    Ov002Player *row;
    int id;
    u32 offset;
    u32 stride;
    u32 base;
    if (slot < MONSTER_SLOTS) {
        stride = sizeof(Ov002Player);
        base = (u32)&DUEL.players[0];
        offset = stride * (turnPlayer & 1);
        row = (Ov002Player *)(offset + base);
        do {
            id = Ov002_GetSlotCardId(turnPlayer, slot);
            switch (id) {
            case 0x17d1:
            case 0x17d5:
            case ARMED_DRAGON_LV3:
            case SILENT_SWORDSMAN_LV3:
            case SILENT_SWORDSMAN_LV5:
            case SILENT_MAGICIAN_LV4:
            case 0x1822:
            case 0x185e:
            case 0x1ad6:
            case 0x1ad7:
            case 0x1adc:
            case 0x1add:
                if (row->slots[slot].faceUp != 0) {
                    Ov002_TryTriggerEffect(((u32)turnPlayer << 31 & 0x80000000) |
                                                   TRIGGER_BITS(EVENT_STANDBY) |
                                                   ((slot << 16) & 0x1f0000) | (u16)id,
                            (u16)(row->slots[slot].card.player +
                                    (row->slots[slot].card.index << 1)),
                            0);
                    DUEL.scanIndex++;
                    return 0;
                }
                break;
            }
            slot = ++DUEL.scanIndex;
        } while (slot < MONSTER_SLOTS);
    }
    return 1;
}
