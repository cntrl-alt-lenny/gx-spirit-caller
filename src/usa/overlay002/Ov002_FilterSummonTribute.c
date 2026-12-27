#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int func_0202f4ac(int card);
extern int func_020317e4(int);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsZoneUsable(int side, int slot);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CanTributeForSummon(int, int, int);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotHasAttribute(int, int, int bit);

int Ov002_FilterSummonTribute(int player, int area, int offset) {
    int slot = area + offset;
    u32 id;
    int count;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SUMMON.specialSummon) {
        if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
            return 0;
        }
    } else {
        id = SUMMON.card;
        switch (id) {
        case 0x164a:
        case 0x164b:
        case 0x164c:
        case 0x164d:
        case 0x164e:
        case 0x164f:
            if (SUMMON.faceUp) {
                int found = 0;
                int slotOffset;
                for (count = FIRST_BACK_ROW, slotOffset = FIRST_BACK_ROW * sizeof(Ov002Slot);
                        count < FIELD_SLOT; count++, slotOffset += sizeof(Ov002Slot)) {
                    int side = SUMMON.player;
                    char *row;
                    row = (char *)&DUEL.players[side & 1];
                    if (func_020317e4(SUMMON.card) ==
                                    ((Ov002Slot *)(row + slotOffset + 0x30))->card.id &&
                            *(u16 *)(slotOffset + (row + 0x38)) != 0) {
                        if (Ov002_GetSlotLinkKind(player, slot, side, count) == 0) {
                            found = 1;
                        }
                    }
                }
                if (!found) {
                    return 0;
                }
            }
            break;
        case VICTORY_DRAGON:
        case 0x1725:
        case 0x1729:
        case 0x1985:
        case 0x1986:
        case 0x1b2e:
        case 0x1b2f:
            if (player != SUMMON.player) {
                return 0;
            }
            {
                int type = Ov002_GetSlotType(player, slot);
                if (type != Card_GetType(id)) {
                    return 0;
                }
            }
            break;
        case 0x194c:
            if (player != SUMMON.player) {
                if (SLOT(player, slot).faceUp == 0) {
                    return 0;
                }
            }
            if (Ov002_GetSlotAttack(player, slot) < 2000) {
                return 0;
            }
            break;
        case 0x1a40:
            if (player != SUMMON.player) {
                if (SLOT(player, slot).faceUp == 0) {
                    return 0;
                }
            }
            if (Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(id)) == 0) {
                return 0;
            }
            break;
        case 0x1a96:
            if (SUMMON.savedCard == id) {
                int side = SUMMON.player;
                if (player != side) {
                    return 0;
                }
                if (side == SLOT(player, slot).card.player) {
                    return 0;
                }
            }
            break;
        case 0x1b2d:
            if (SUMMON.savedCard == id) {
                if (player != SUMMON.player) {
                    if (SLOT(player, slot).faceUp == 0) {
                        return 0;
                    }
                }
                if (func_0202f4ac(Ov002_GetSlotCardId(player, slot)) == 0) {
                    return 0;
                }
            }
            break;
        }
        if (Ov002_CanTributeForSummon(SUMMON.player, player, slot) == 0) {
            return 0;
        }
    }
    {
        count = SUMMON.count;
        /* With no free zone, the first tribute must make room. */
        if (count == 0) {
            if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
                if (player != SUMMON.player || Ov002_IsZoneUsable(player, slot) == 0) {
                    return 0;
                }
            }
        } else {
            int i;
            for (i = 0; i < count; i++) {
                if ((u16)((u8)player | ((u8)slot << 8)) == SUMMON.list[i]) {
                    return 0;
                }
            }
        }
    }
    return PICK_TARGET_MASK;
}
