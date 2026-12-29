#include "../game/ov002_view.h"
#include "../game/ov002_card_info.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_dialog.h"
#include "game/ov002_extra_cards.h"
#include <nitro/g2.h>

enum { STAT_NORMAL = 1, STAT_RAISED, STAT_LOWERED };
enum { DIGIT_ZERO = 0x91, UNKNOWN_STAT = 0x9e, MAX_SHOWN_STAT = 99999 };

extern struct { int f0; unsigned int :3; unsigned int mode:2; unsigned int :27; } gSave;
extern struct { char pad[0x90]; Ov002BoardLocation input; } data_ov002_022d1830;
extern Ov002BoardView gOv002_BoardView;
extern Ov002Dialog gOv002_Dialog;
extern struct { char pad[0x38]; unsigned int f; } gSharedState;
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_GetLowestSteelScorpionValue(int player, int slot);
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);
extern int Ov002_CountMagicReflectorCounters(int player, int slot);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_ComputeSlotLevel(int player, int slot, int baseOnly);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern void Ov002_LoadCardTypeIcon(Ov002CardInfo *info, int kind);
extern void Ov002_LoadSpellTrapIcon(Ov002CardInfo *info, int icon);
extern void Ov002_LoadCardAttributeIcon(Ov002CardInfo *info, int attribute);
extern void Ov002_LoadCounterChoiceIcon(Ov002CardInfo *info, int choice);
extern void Ov002_DrawCardInfoName(Ov002CardInfo *info, unsigned int packedName);
extern void Ov002_DrawPileInfo(Ov002CardInfo *info, Ov002BoardLocation *location);

/* Draw the numbers from right to left. The name scrolls in the space left over. */
void Ov002_DrawCardInfo(Ov002CardInfo *info) {
    int id, remaining, row;
    unsigned short *top, *bottom;
    int width, digits, colour, value, temp;
    int defenceColour, defense;
    Ov002BoardCard *entry;
    Ov002BoardLocation input;

    row = (int)gSave.mode / 2 ? 22 : 0;
    input = data_ov002_022d1830.input;
    id = 0;
    entry = Ov002_FetchBoardCardEntry(&gOv002_BoardView.entries, input.player, input.area, input.index);
    if (entry && entry->active) {
        Ov002BoardLocation flags, other;
        flags = entry->location;
        if (flags.faceUp || DUEL.duelKind == 3 || (other = flags,
                DUEL_INFO.localPlayer == other.player)) {
            id = entry->cardId;
        }
    }
    if (gOv002_DuelScene.inputState == 2 && (int)gOv002_Dialog.choice > 0) {
        id = gOv002_Dialog.choice;
        input.area = 16;
    }
    switch (input.area) {
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        Ov002_DrawPileInfo(info, &input);
        return;
    }
    if (id > 1) {
        remaining = 32;
        top = (unsigned short *)G2S_GetBG0ScrPtr() + (row * 32 + 31);
        bottom = (unsigned short *)G2S_GetBG0ScrPtr() + ((row + 1) * 32 + 31);
        if (input.area + input.index <= LAST_MONSTER_SLOT || Card_IsMonster(id)) {
            if (info->dirty != 0 || (unsigned short)id != (unsigned short)info->name) {
                if (input.area + input.index <= LAST_MONSTER_SLOT) {
                    Ov002_ComputeCardStats(input.player, input.area + input.index, &info->stats);
                    info->baseLevel = Ov002_ComputeSlotLevel(input.player, input.area + input.index,
                            1);
                } else {
                    info->stats.id = id;
                    info->stats.attack = (short)Card_GetAttackOrUnknown(id);
                    info->stats.defense = (short)Card_GetDefenceOrUnknown(id);
                    info->stats.baseAttack = info->stats.attack;
                    info->stats.baseDefense = info->stats.defense;
                    info->stats.level = Card_GetLevel(id);
                    info->baseLevel = info->stats.level;
                    info->stats.attribute = Card_GetAttribute(id);
                    info->stats.kind = Card_GetType(id);
                    if (input.area == HAND) {
                        Ov002CardWord *hand = DUEL.players[input.player & 1].hand;
                        info->stats.level = Ov002_GetHandCardLevel(input.player,
                                hand[input.index].index * 2 + hand[input.index].player);
                    }
                }
                value = info->stats.attack;
                if (value > MAX_SHOWN_STAT) {
                    value = MAX_SHOWN_STAT;
                }
                info->stats.attack = value;
                value = info->stats.defense;
                if (value > MAX_SHOWN_STAT) {
                    value = MAX_SHOWN_STAT;
                }
                info->stats.defense = value;
                info->dirty = 0;
            }
            Ov002_DrawCardInfoName(info, (unsigned short)info->stats.id |
                    ((unsigned short)((info->stats.id != id) << 1) << 16));
            temp = info->stats.defense;
            value = info->stats.attack;
            width = ((value > temp ? value : temp) >= 10000) + 4;
            if (value > info->stats.baseAttack) {
                colour = STAT_RAISED;
            } else if (value < info->stats.baseAttack) {
                colour = STAT_LOWERED;
            } else {
                colour = STAT_NORMAL;
            }
            digits = 0;
            if (value < 0) {
                *top--= (colour << 12) | UNKNOWN_STAT;
                digits++;
            } else {
                do {
                    *top--= (value % 10 + DIGIT_ZERO) | (colour << 12);
                    value /= 10;
                    digits++;
                } while (value);
            }
            while (digits++ < width) {
                *top--= 0;
            }
            *top = 0x4089;
            remaining -= width + 1;
            temp = info->stats.baseDefense;
            defense = info->stats.defense;
            if (defense > temp) {
                defenceColour = STAT_RAISED;
            } else if (defense < temp) {
                defenceColour = STAT_LOWERED;
            } else {
                defenceColour = STAT_NORMAL;
            }
            digits = 0;
            if (defense < 0) {
                *bottom--= (defenceColour << 12) | UNKNOWN_STAT;
                digits++;
            } else {
                do {
                    *bottom--= (defense % 10 + DIGIT_ZERO) | (defenceColour << 12);
                    defense /= 10;
                    digits++;
                } while (defense);
            }
            while (digits++ < width) {
                *bottom--= 0;
            }
            *bottom = 0x408a;
            if (info->stats.level > info->baseLevel) {
                colour = STAT_RAISED;
            } else if (info->stats.level < info->baseLevel) {
                colour = STAT_LOWERED;
            } else {
                colour = STAT_NORMAL;
            }
            top[-1] = 0x408b;
            bottom[-1] = (info->stats.level + DIGIT_ZERO) | (colour << 12);
            Ov002_LoadCardAttributeIcon(info, info->stats.attribute);
            remaining -= 3;
            top[-3] = 0x4081;
            top[-2] = 0x4082;
            bottom[-3] = 0x4083;
            bottom[-2] = 0x4084;
            top -= 4;
            bottom -= 4;
            if (info->stats.kind != 0 && info->stats.kind <= 21) {
                Ov002_LoadCardTypeIcon(info, info->stats.kind);
                remaining -= 2;
                top[-1] = 0x407d;
                *top = 0x407e;
                top -= 2;
                bottom[-1] = 0x407f;
                *bottom = 0x4080;
                bottom -= 2;
            }
        } else {
            if (id == PROHIBITION && (gSharedState.f & 0x40) && (temp = DUEL.players[input.player &
                    1].slots[input.area + input.index].counter) != 0) {
                Ov002_DrawCardInfoName(info, (unsigned short)temp | 0x30000);
            } else {
                Ov002_DrawCardInfoName(info, id);
            }
            Ov002_LoadCardAttributeIcon(info, Card_GetAttribute(id));
            top[-1] = 0x4081;
            *top = 0x4082;
            top -= 2;
            bottom[-1] = 0x4083;
            *bottom = 0x4084;
            bottom -= 2;
            remaining -= 2;
            temp = Card_GetIcon(id);
            if (temp) {
                Ov002_LoadSpellTrapIcon(info, temp);
                remaining -= 2;
                top[-1] = 0x407d;
                *top = 0x407e;
                top -= 2;
                bottom[-1] = 0x407f;
                *bottom = 0x4080;
                bottom -= 2;
            }
        }
        if (input.area <= FIELD_SLOT && DUEL.players[input.player & 1].slots[input.area].active) {
            temp = 0;
            switch ((unsigned short)info->name) {
            case DNA_SURGERY:
            case THE_REGULATION_OF_TRIBE:
            case 0x14cc:
            case ARRAY_OF_REVEALING_LIGHT:
                temp = DUEL.players[input.player & 1].slots[input.area].counter;
                if (temp) {
                    temp += 7;
                }
                break;
            case SCROLL_OF_BEWITCHMENT:
            case DNA_TRANSPLANT:
            case 0x197d:
            case ELEMENTAL_ABSORBER:
                temp = DUEL.players[input.player & 1].slots[input.area].counter;
                break;
            }
            if (temp) {
                Ov002_LoadCounterChoiceIcon(info, temp);
                remaining -= 2;
                top[-1] = 0x4085;
                *top = 0x4086;
                top -= 2;
                bottom[-1] = 0x4087;
                *bottom = 0x4088;
                bottom -= 2;
            }
            value = Ov002_GetSlotCounterBelowLimit(input.player, input.area);
            if (value >= 0) {
                *top--= 0x408c;
                *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                remaining--;
                value /= 10;
                while (value) {
                    *top--= 0;
                    *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                    remaining--;
                    value /= 10;
                }
            }
            value = Ov002_GetLowestSteelScorpionValue(input.player, input.area);
            if (value != 0) {
                *top--= 0x4090;
                *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                remaining--;
                value /= 10;
                while (value) {
                    *top--= 0;
                    *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                    remaining--;
                    value /= 10;
                }
            }
            value = Ov002_GetSlotSpellCounterCount(input.player, input.area);
            if (value != 0) {
                *top--= 0x408d;
                *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                remaining--;
                value /= 10;
                while (value) {
                    *top--= 0;
                    *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                    remaining--;
                    value /= 10;
                }
            }
            value = Ov002_GetUncappedSlotCounterCount(input.player, input.area);
            if (value != 0) {
                *top--= 0x408e;
                *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                remaining--;
                value /= 10;
                while (value) {
                    *top--= 0;
                    *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                    remaining--;
                    value /= 10;
                }
            }
            value = Ov002_CountMagicReflectorCounters(input.player, input.area);
            if (value != 0) {
                *top--= 0x408f;
                *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                remaining--;
                value /= 10;
                while (value) {
                    *top--= 0;
                    *bottom--= (unsigned short)(value % 10 + DIGIT_ZERO) | 0x1000;
                    remaining--;
                    value /= 10;
                }
            }
        }
        if (info->availableTiles == remaining) {
            return;
        }
        info->availableTiles = remaining;
        info->scrollTicks = 0;
        info->firstTile = -1;
    } else {
        Ov002_DrawCardInfoName(info, 0);
    }
}
