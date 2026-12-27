#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

/* This label is 0x1000 bytes into DUEL. Here the filter is called directly. */
typedef struct {
    char pad0[0xd48];
    int selectionKind;
    int selectionActive;
    char padd50[0x30];
    int unk1d80;
    int (*filter)(int, int, int);
} SelectionView;
#define SELECTION (*(SelectionView *)&TURN)
enum { SELECT_MAIN = 2, SELECT_ATTACKER, SELECT_SUMMON = 6 };

extern char data_ov002_022cf098[];
#define HAND_COUNT(p) (*(u32 *)(data_ov002_022cf098 + ((p) & 1) * sizeof(Ov002Player)))

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetHandActionMask(int card, int player, int handIndex);
extern int Ov002_GetMonsterActionMask(int card, int player, int slot);
extern int Ov002_GetSpellTrapActionMask(int card, int player, int slot);
extern int Ov002_GetEventActionMask(int player, int area, unsigned int index);
extern int Ov002_GetChainReplyActionMask(int previousLink, int player, int area,
        unsigned int index);
extern int Ov002_GetAreaViewMask(int player, int area);
extern int Ov002_GetAreaEffectMask(int player, int area);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);

int Ov002_GetSelectionActionMask(int player, int area, u32 index) {
    int actions;
    if (!SELECTION.selectionActive) {
        return 0;
    }
    switch (SELECTION.selectionKind) {
    case 1:
        switch (area) {
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            actions = Ov002_GetAreaViewMask(player, area);
            actions |= Ov002_GetAreaEffectMask(player, area);
            if (player == DUEL_INFO.localPlayer && area == DECK) {
                actions |= 0x1000;
            }
            return actions;
        }
        break;
    case SELECT_MAIN:
    case SELECT_ATTACKER:
        switch (area) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            area += index;
            if (!SLOT(player, area).card.id) {
                return 0;
            }
            return Ov002_GetMonsterActionMask(Ov002_GetSlotCardId(player, area), player, area);
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            area += index;
            if (!SLOT(player, area).card.id) {
                return 0;
            }
            return Ov002_GetSpellTrapActionMask(Ov002_GetSlotCardId(player, area), player, area);
        case HAND:
            if (index >= HAND_COUNT(player)) {
                return 0;
            }
            return Ov002_GetHandActionMask(DUEL.players[player & 1].hand[index].id, player, index);
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            actions = Ov002_GetAreaViewMask(player, area);
            actions |= Ov002_GetAreaEffectMask(player, area);
            if (player == DUEL_INFO.localPlayer && area == DECK) {
                actions |= 0x400;
            }
            return actions;
        }
        break;
    case SELECT_EVENT_REPLY:
        return Ov002_GetEventActionMask(player, area, index);
    case SELECT_CHAIN_REPLY:
        return Ov002_GetChainReplyActionMask((int)&LINKS[EFFECTS.current - 1], player, area, index);
    case SELECT_SUMMON:
        if (player == DUEL_INFO.localPlayer && area == HAND) {
            Ov002CardWord *entry;
            if (index >= HAND_COUNT(player)) {
                return 0;
            }
            entry = &DUEL.players[player & 1].hand[index];
            return Ov002_GetNormalSummonOrSetMaskByMode(player, COPY_AT(entry), 1, SUMMON.option);
        }
        break;
    case 7:
    case 9:
        if (SELECTION.filter) {
            if (area == HAND && index >= HAND_COUNT(player)) {
                return 0;
            }
            return SELECTION.filter(player, area, index);
        }
        break;
    case 8:
    case 10:
        if (SELECTION.filter && (int)(area + index) <= FIELD_SLOT) {
            if (SELECTION.filter((int)EFFECTS.effect, player, area + index)) {
                return PICK_TARGET_MASK;
            }
            SELECTION.unk1d80 = 9;
        }
        break;
    }
    return 0;
}
