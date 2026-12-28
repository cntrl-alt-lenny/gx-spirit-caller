struct Ov002PhaseBar;
struct Ov002BoardView;
struct Ov002BoardMarkers;
struct Ov002BoardEntries;
#include "../game/ov002_view.h"
#include "game/ov002_screen.h"
#include "../game/ov002_board.h"
#include "../game/ov002_field.h"
#include "../game/ov002_animation.h"
#include "game/ov002_extra_cards.h"

enum { TURN_CLOCK_TICKS = 10800, TARGET_TICKS = 32, MAGIC_REFLECTOR_COUNTER = MAGIC_REFLECTOR };

/* This second view keeps the location reloads after starting the effect. */
typedef struct { u16 player : 1, area : 5, index : 8, flags : 2; } EffectLocation;

/* Passing these three words separately changes the generated loads. */
typedef struct {
    int values[3];
} ScreenArgs;

extern Ov002PileView gOv002_PileViews[][4];
/* A typed array shifts the relocation to the shuffle timer. */
extern char gOv002_HandViews[];
#define HAND_VIEW(i) ((Ov002HandView *)(gOv002_HandViews + (i) * 0xcc))
extern Ov002BoardView gOv002_BoardView;
extern struct { char pad0[0x20]; int dirty; } gOv002_CardInfo;
extern struct {
    char pad0[0x90];
    Ov002BoardLocation cursor;  /* gOv002_BoardView.cursor */
    char pad92[0x5a];
    u16 id;
} data_ov002_022d1830;
extern char gSharedState[], gOv002_Battle[], gOv002_CommandQueue[], data_ov002_022d008c[];
extern char gOv002_Dialog[];
extern struct Ov002PhaseBar gOv002_PhaseBar;
extern Ov002Animation gOv002_DuelEffects;
extern struct { int mode, player; } gOv002_DuelInfo;
/* Reading the ID as a halfword keeps the original load width. */
typedef struct { u16 id : 13, rest : 3; u16 other; } DisplayCard;
extern DisplayCard gOv002_DuelCardRecords[];

extern void Card_SetDuelUseMark(int card, int enabled);
extern int Card_IsMonster(int id);
extern int Card_IsPlacedByEffectOnly(int card);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayMusic(int music, int flags, int value, int fade);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_GetSlotSpellCounterCount(int arg0, int arg1);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);
extern int Ov002_CountMagicReflectorCounters(int a, int b);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_ChooseDuelMusic(void);
/* Narrowing the ID here adds an instruction to the screen command. */
extern int Ov002_IsCurrentSpiritCard(int cardId);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_RecordDuelResult(int result, int reason);
extern void Ov002_RevealHandView(Ov002HandView *hand, int reveal);
extern void Ov002_RefreshPileView(Ov002PileView *pile);
struct Ov002Dialog;
extern void Ov002_OpenDialog(struct Ov002Dialog *self, int mode, u32 text, u32 bits);
extern void Ov002_StartDuelBannerMode(Ov002Banner *banner, unsigned int mode, int index);
extern void Ov002_SetBoardCursor(struct Ov002BoardMarkers *board, int player, int area, int index);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(struct Ov002BoardEntries *board, int player, int area, int index);
extern void Ov002_AddBoardCard(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src);
extern void Ov002_ChangeBoardCardPosition(void *board, Ov002BoardLocation *location);
extern void Ov002_MoveBoardCard(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src, Ov002BoardLocation *dst);
extern void Ov002_MoveBoardCardImmediately(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src, Ov002BoardLocation *dst);
extern void Ov002_SwapBoardCards(struct Ov002BoardEntries *board, Ov002BoardLocation *src, Ov002BoardLocation *dst);
extern void Ov002_ShowBoardCardBriefly(struct Ov002BoardMarkers *board, int player, int area, int index);
extern void Ov002_MarkTributeOrFusionMaterial(struct Ov002BoardMarkers *marks, int player, int area, int index, int fusion);
extern void Ov002_ConsumeMaterialMark(struct Ov002BoardMarkers *marks, int player, int area, int index, int fusion);
extern void Ov002_LoadSelectionCursor(struct Ov002BoardView *unused0);
extern void Ov002_AddChainLinkDisplay(struct Ov002BoardMarkers *self, int player, int area, int linkNumber);
extern void Ov002_StartResolvingLinkDisplay(struct Ov002BoardMarkers *self, int linkNumber);
extern void Ov002_RefreshSelectableCards(struct Ov002BoardMarkers *board, int reset);
extern void Ov002_StartAttackArrow(Ov002BoardView *board, int target, int targetSlot);
extern void Ov002_LoadFieldSpellBackground(struct Ov002BoardView *unusedBoard, int fieldIdOrIndex);
extern void Ov002_PhaseDisplayStub(void *unused0, int unused1);
struct Ov002Dialog;
extern void Ov002_OpenCardListDialog(struct Ov002Dialog *dialog, int kind);
extern void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, u16 active);
extern void Ov002_SetPhaseBar(struct Ov002PhaseBar *bar, int player, int phase);
struct Ov002StatusPanel;
extern void Ov002_SetDuelistExpression(struct Ov002StatusPanel *self, int side, int expression);
extern void Ov002_SetStatusPhase(Ov002DuelStatus *status, int player, int phase);
extern void Ov002_SetDisplayedLifePoints(struct Ov002StatusPanel *self, int side, int lifePoints);
extern void Ov002_StartLifePointChange(struct Ov002StatusPanel *self, signed long side, int delta, int mode);
extern int Ov002_StartDuelEffect(Ov002Animation *effects, int mode, int argument);
extern int Ov002_SetDuelEffectCard(Ov002Animation *effects, int cardId);
extern int Ov002_SetDuelEffectLocations(Ov002Animation *effects, Ov002BoardLocation from,
        Ov002BoardLocation to);

#define BOARD gOv002_BoardView
#define BASE ((char *)&BOARD)
#define EFFECTS (&gOv002_DuelEffects)
#define SCENE gOv002_DuelScene
#define STATUS (&gOv002_DuelStatus.panel)
#define SELECT(player, area, index) Ov002_SetBoardCursor(&BOARD.markers, player, area, index)
#define START_EFFECT(mode, value) Ov002_StartDuelEffect(EFFECTS, mode, value)
#define SET_CARD(id) Ov002_SetDuelEffectCard(EFFECTS, id)
#define BANNER(mode, value) Ov002_StartDuelBannerMode(&gOv002_DuelBanner, mode, value)
#define SET_LOCATION(pos, side, zone, sub) \
    (pos).player = (side);                 \
    (pos).area = (zone);                   \
    (pos).index = (sub);                   \
    (pos).faceUp = 0;                      \
    (pos).battlePosition = 0

/* Each screen interprets the three words differently. A zero return means no handler. */
int Ov002_StartScreenCommand(int command, ScreenArgs args) {
    Ov002BoardLocation moveFrom, moveTo, swapFrom, swapTo, added, placement;
    Ov002BoardLocation changed, deckTop, handCard, activation, summon, material;
    Ov002BoardLocation unusedTo, destroyed, linkFrom, linkTo, removed, preview;

    switch (command) {
    case SCREEN_DUEL_START:
        SCENE.clock = TURN_CLOCK_TICKS;
        return 1;

    case SCREEN_MOVE_CARD: {
        unsigned int packed = (unsigned int)args.values[0];
        int cardId = gOv002_DuelCardRecords[(u16)packed].id;
        moveFrom = *(Ov002BoardLocation *)&args.values[1];
        moveTo = *(Ov002BoardLocation *)&args.values[2];
        switch ((u16)(packed >> 16)) {
        case 0:
        case 1:
        case 3:
        case 4:
            if (moveTo.area != REMOVED) {
                Ov002_SetDuelEffectLocations(EFFECTS, moveFrom, moveTo);
                START_EFFECT(DUEL_EFFECT_CARD_MOVE, 0);
                SET_CARD(cardId);
                Ov002_MoveBoardCard(&BOARD.markers, cardId, &moveFrom, &moveTo);
                break;
            }
            /* Moves to the removed pile skip the animation. */
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
            Ov002_MoveBoardCardImmediately(&BOARD.markers, cardId, &moveFrom, &moveTo);
            break;
        }
        if (Card_IsPlacedByEffectOnly(cardId) && moveTo.area >= FIRST_BACK_ROW &&
                moveTo.area <= FIELD_SLOT - 1) {
            Card_SetDuelUseMark(cardId, 1);
        }
        return 1;
    }

    case SCREEN_SWAP_CARDS: {
        swapFrom = *(Ov002BoardLocation *)&args.values[1];
        swapTo = *(Ov002BoardLocation *)&args.values[2];
        Ov002_SwapBoardCards(&BOARD.entries, &swapFrom, &swapTo);
        return 1;
    }

    case SCREEN_ADD_CARD: {
        added = *(Ov002BoardLocation *)&args.values[0];
        int *cardId = &args.values[1];
        int area, index, player;
        index = added.index;
        area = added.area;
        player = added.player;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&BOARD.entries, player, area, index);
        if (entry && entry->active) {
            entry->cardId = *cardId;
        } else {
            int faceUp = added.faceUp, battlePosition = added.battlePosition;
            placement.player = (u16)player;
            placement.area = (u16)area;
            placement.index = (u16)index;
            placement.faceUp = (u16)faceUp;
            placement.battlePosition = (u16)battlePosition;
            Ov002_AddBoardCard(&BOARD.markers, *cardId, &placement);
        }
        return 1;
    }

    case SCREEN_CHANGE_POSITION: {
        changed = *(Ov002BoardLocation *)&args.values[0];
        int showReveal = (int)args.values[1];
        Ov002_ChangeBoardCardPosition(BASE, &changed);
        if (changed.area <= LAST_MONSTER_SLOT && changed.faceUp && showReveal) {
            Ov002BoardCard *entry;
            START_EFFECT(DUEL_EFFECT_REVEAL, 0);
            entry = Ov002_FetchBoardCardEntry(&BOARD.entries, changed.player, changed.area, 0);
            if (entry && entry->active) {
                Card_SetDuelUseMark(entry->cardId, 1);
            }
        }
        return 1;
    }

    case SCREEN_PILE_COUNT:
    case SCREEN_REORDER_PILE: {
        int area = args.values[1], player = args.values[0];
        Ov002PileView *entry;
        if (area < EXTRA_DECK) {
            entry = 0;
        } else {
            entry = &gOv002_PileViews[player][area - EXTRA_DECK];
        }
        Ov002_RefreshPileView(entry);
        return 1;
    }

    case SCREEN_FOCUS: {
        int player = (int)args.values[0], area = (int)args.values[1], index = (int)args.values[2];
        SELECT(player, area, index);
        return 1;
    }

    case SCREEN_TARGET: {
        unsigned packedPlayer = (unsigned)args.values[0], packedArea = (unsigned)args.values[1];
        int player = (unsigned char)packedPlayer, showText = (unsigned char)((u16)packedPlayer >>
                8), area = (unsigned char)packedArea, index = (unsigned char)((u16)packedArea >> 8);
        if (showText) {
            Ov002_ShowBoardCardBriefly(&BOARD.markers, player, area, index);
        } else {
            preview.player = player;
            preview.area = area;
            preview.index = index;
            preview.faceUp = 1;
            preview.battlePosition = 0;
            data_ov002_022d1830.cursor = preview;
            BOARD.previewTicks = TARGET_TICKS;
        }
        {
            int delay = SCENE.inputDelay;
            SCENE.inputDelay = delay < TARGET_TICKS ? TARGET_TICKS : delay;
        }
        return 1;
    }

    case SCREEN_NEXT_TURN: {
        int *player = &args.values[0];
        BANNER(BANNER_NEXT_TURN, player[0]);
        Ov002_SetStatusPhase(&gOv002_DuelStatus, player[0], 7);
        Ov002_SetPhaseBar(&gOv002_PhaseBar, player[0], 7);
        Ov002_PhaseDisplayStub(BASE, 7);
        SELECT(player[0], -1, 0);
        SCENE.clock = TURN_CLOCK_TICKS;
        return 1;
    }

    case SCREEN_PHASE: {
        int *player = &args.values[0], *phase = &args.values[1];
        if (args.values[1] == BATTLE_PHASE) {
            BOARD.attacker = *player;
            BOARD.arrowState = ARROW_ATTACKERS;
            BOARD.attackerSlot = -1;
        } else if (*(int *)(data_ov002_022d008c + 0xcf8) == BATTLE_PHASE) {
            BOARD.arrowState = ARROW_OFF;
        }
        Ov002_SetStatusPhase(&gOv002_DuelStatus, *player, *phase);
        Ov002_SetPhaseBar(&gOv002_PhaseBar, *player, *phase);
        BANNER(BANNER_PHASE, *phase);
        SELECT(*player, -1, 0);
        return 1;
    }

    case SCREEN_ATTACKERS: {
        int player = (int)args.values[0];
        BOARD.attacker = player;
        BOARD.arrowState = ARROW_ATTACKERS;
        BOARD.attackerSlot = -1;
        return 1;
    }

    case SCREEN_BATTLE_DAMAGE: {
        int *firstAmount = &args.values[0], *secondAmount = &args.values[1];
        int banner = BOARD.targetSlot > LAST_MONSTER_SLOT ? 2 : 1;
        SELECT(*(int *)(gOv002_Battle + 0), *(int *)(gOv002_Battle + 0x1c), 0);
        BANNER(BANNER_PICTURE, banner);
        START_EFFECT(DUEL_EFFECT_BATTLE_DAMAGE, (u16)*firstAmount | ((unsigned)(u16)*secondAmount <<
                16));
        return 1;
    }

    case SCREEN_AIM:
        BOARD.arrowState = ARROW_AIM;
        return 1;

    case SCREEN_FOCUS_ATTACKER: {
        int slot = args.values[0];
        int *targetPlayer = &args.values[1], *targetSlot = &args.values[2];
        BOARD.arrowState = ARROW_SELECTED;
        if (BOARD.attackerSlot < 0) {
            BOARD.arrowProgress = 0;
        }
        {
            int progress = BOARD.arrowProgress;
            BOARD.arrowProgress = progress >= ARROW_TURN_END ? ARROW_TURN_END : progress;
        }
        BOARD.attackerSlot = slot;
        SELECT(BOARD.attacker, BOARD.attackerSlot, 0);
        if (*targetSlot >= 0) {
            Ov002_StartAttackArrow(&BOARD, *targetPlayer, *targetSlot);
        }
        return 1;
    }

    case SCREEN_SELECT_CARDS:
        Ov002_SetActionMenuActive((void *)&gOv002_ActionMenu, 1);
        Ov002_LoadSelectionCursor(&BOARD);
        Ov002_RefreshSelectableCards(&BOARD.markers, 1);
        return 1;

    case SCREEN_MARK_TRIBUTE:
    case SCREEN_MARK_MATERIAL: {
        int *player = &args.values[0], *area = &args.values[1];
        unsigned int packed = args.values[2];
        u16 markIndex = packed >> 16;
        u16 cardIndex = Ov002_FindCard((u16)packed) >> 16;
        if (command != SCREEN_MARK_MATERIAL) {
            markIndex = cardIndex;
        }
        Ov002_MarkTributeOrFusionMaterial(&BOARD.markers, *player, *area, markIndex,
                command == SCREEN_MARK_MATERIAL);
        return 1;
    }

    case SCREEN_CLEAR_TRIBUTES:
    case SCREEN_CLEAR_MATERIALS:
        *(int *)(BASE + 0x5b4) = 0;
        return 1;

    case SCREEN_USE_TRIBUTE:
    case SCREEN_USE_MATERIAL: {
        int *player = &args.values[0], *area = &args.values[1];
        unsigned int packed = args.values[2];
        int markIndex = (u16)(packed >> 16);
        int cardIndex = (u16)(Ov002_FindCard((u16)packed) >> 16);
        if (command != SCREEN_USE_MATERIAL) {
            markIndex = cardIndex;
        }
        Ov002_ConsumeMaterialMark(&BOARD.markers, *player, *area, markIndex, command == SCREEN_USE_MATERIAL);
        SELECT(*player, *area, cardIndex);
        int side = *player, zone = *area;
        SET_LOCATION(unusedTo, 0, 0, 0);
        SET_LOCATION(material, side, zone, cardIndex);
        Ov002_SetDuelEffectLocations(EFFECTS, material, unusedTo);
        START_EFFECT(DUEL_EFFECT_MATERIAL, command == SCREEN_USE_MATERIAL);
        return 1;
    }

    case SCREEN_SHUFFLE_MONSTERS: {
        int *player = &args.values[0], *slotMask = &args.values[1];
        int slot;
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if ((*slotMask >> slot) & 1) {
                Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&BOARD.entries, *player, 0, slot);
                if (entry && entry->active) {
                    entry->cardId = Ov002_GetRawCardIdAt(*player, slot, 0);
                    entry->flashTicks = 32;
                }
            }
        }
        SELECT(*player, 2, 0);
        START_EFFECT(DUEL_EFFECT_MONSTER_SHUFFLE, (u16)*player | ((unsigned)(u16)*slotMask << 16));
        return 1;
    }

    case SCREEN_PROMPT: {
        int mode = (int)args.values[0], text = (int)args.values[1], options = (int)args.values[2];
        Ov002_OpenDialog((void *)gOv002_Dialog, mode, text, options);
        return 1;
    }

    case SCREEN_CARD_LIST: {
        int *values = &args.values[0];
        Ov002_OpenCardListDialog((void *)gOv002_Dialog, values[1]);
        return 1;
    }

    case SCREEN_ADD_LINK: {
        int player = (int)args.values[0], area = (int)args.values[1], linkNumber =
                (int)args.values[2];
        Ov002_AddChainLinkDisplay(&BOARD.markers, player, area, linkNumber);
        return 1;
    }

    case SCREEN_RESOLVE_LINK: {
        int *player = &args.values[0], *area = &args.values[1];
        SELECT(*player, *area, 0);
        Ov002_StartResolvingLinkDisplay(&BOARD.markers, args.values[2]);
        BANNER(BANNER_PICTURE, 5);
        return 1;
    }

    case SCREEN_SHUFFLE_DECK: {
        int player = (int)args.values[0];
        SELECT(player, DECK, 0);
        START_EFFECT(DUEL_EFFECT_DECK_SHUFFLE, 0);
        return 1;
    }

    case SCREEN_FLIP_DECK_TOP: {
        int player = (int)args.values[0], area = (int)args.values[1];
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&BOARD.entries, player, area, 0);
        deckTop = entry->location;
        Ov002BoardLocation *location = &deckTop;
        location->faceUp ^= 1;
        Ov002_ChangeBoardCardPosition(BASE, location);
        return 1;
    }

    case SCREEN_SHUFFLE_HAND: {
        int player = (int)args.values[0];
        HAND_VIEW(player)->shuffleTicks = HAND_SHUFFLE_TICKS;
        START_EFFECT(DUEL_EFFECT_HAND_SHUFFLE, player);
        return 1;
    }

    case SCREEN_REVEAL_HAND_CARD: {
        int *player = &args.values[0], *index = &args.values[1];
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&BOARD.entries, args.values[0], HAND,
                args.values[1]);
        if (entry) {
            handCard = entry->location;
            handCard.faceUp = 1;
            entry->location = handCard;
            entry->moveTicks = CARD_MOVE_TICKS;
            Ov002_ShowBoardCardBriefly(&BOARD.markers, *player, HAND, *index);
        }
        return 1;
    }

    case SCREEN_REVEAL_HAND: {
        int *player = &args.values[0];
        int *open = &args.values[1];
        int reveal;
        if (player[0] == gOv002_DuelInfo.player || *open) {
            reveal = 1;
        } else {
            reveal = 0;
        }
        Ov002_RevealHandView(HAND_VIEW(player[0]), reveal);
        return 1;
    }

    case SCREEN_SET_LIFE: {
        int player = (int)args.values[0], life = (int)args.values[1];
        Ov002_SetDisplayedLifePoints(STATUS, player, life);
        return 1;
    }

    case SCREEN_CHANGE_LIFE: {
        int *values = &args.values[0];
        int *delta = &args.values[1];
        unsigned int packed = values[2];
        unsigned char kind = (u16)packed >> 8;
        if (!(packed & 255)) {
            switch (kind) {
            case 0:
                kind = 1;
                break;
            case 1:
                kind = 2;
                break;
            case 2:
            case 3:
                kind = 3;
                break;
            case 4:
                kind = 0;
                break;
            }
            Ov002_StartLifePointChange(STATUS, values[0], *delta, kind);
        }
        return 1;
    }

    case SCREEN_RESULT: {
        int *result = &args.values[0], *reason = &args.values[1];
        Ov002_SetDuelistExpression(STATUS, gOv002_DuelInfo.player, *result == 1 ? 1 :
                2);
        Ov002_SetDuelistExpression(STATUS, gOv002_DuelInfo.player ^ 1, *result == 2 ?
                1 : 2);
        gOv002_DuelStatus.unk40 = -1;
        gOv002_DuelStatus.unk3C = -1;
        START_EFFECT(DUEL_EFFECT_RESULT, *result);
        Ov002_RecordDuelResult(*result, *reason);
        return 1;
    }

    case SCREEN_ACTIVATION: {
        activation = *(Ov002BoardLocation *)&args.values[0];
        int cardId = args.values[1];
        if (activation.area == DECK) {
            activation.area = 31;
        }
        SELECT(activation.player, activation.area, activation.index);
        BANNER(BANNER_PICTURE, 0);
        START_EFFECT(DUEL_EFFECT_ACTIVATION, 0);
        SET_CARD(cardId);
        if (Card_IsMonster(cardId)) {
            if (((EffectLocation *)&activation)->area < 16) {
                Card_SetDuelUseMark(cardId, 1);
            }
        } else {
            Card_SetDuelUseMark(cardId, 1);
        }
        if (((EffectLocation *)&activation)->player == gOv002_DuelInfo.player &&
                Ov002_IsCurrentSpiritCard(cardId)) {
            SCENE.unkCC = 1;
        }
        return 1;
    }

    case SCREEN_DESTRUCTION: {
        int *values = &args.values[0];
        int area = (unsigned char)values[1], index = (unsigned char)((u16)values[1] >> 8);
        int cardId = gOv002_DuelCardRecords[values[2]].id;
        SELECT(values[0], area, index);
        int side = values[0];
        int zone = area, offset = index;
        SET_LOCATION(unusedTo, 0, 0, 0);
        SET_LOCATION(destroyed, (u16)side, (unsigned char)zone, (unsigned char)offset);
        Ov002_SetDuelEffectLocations(EFFECTS, destroyed, unusedTo);
        START_EFFECT(DUEL_EFFECT_DESTRUCTION, 0);
        SET_CARD(cardId);
        return 1;
    }

    case SCREEN_BATTLE_DESTRUCTION: {
        int *values = &args.values[0];
        int cardId = gOv002_DuelCardRecords[values[2]].id;
        SELECT(values[0], values[1], 0);
        START_EFFECT(DUEL_EFFECT_BATTLE_DESTRUCTION, 0);
        SET_CARD(cardId);
        return 1;
    }

    case SCREEN_PLACEMENT: {
        int player = (int)args.values[0], area = (int)args.values[1];
        SELECT(player, area, 0);
        START_EFFECT(DUEL_EFFECT_PLACEMENT, 0);
        return 1;
    }

    case SCREEN_SLOT_LINK: {
        int source = args.values[0];
        int player = (unsigned char)source, slot = (unsigned char)((u16)source >> 8), other,
                otherSlot = args.values[1];
        other = (unsigned char)otherSlot;
        otherSlot = (unsigned char)((u16)otherSlot >> 8);
        SELECT(player, slot, 0);
        START_EFFECT(DUEL_EFFECT_SLOT_LINK, 0);
        int fromPlayer = player, fromSlot = slot, toPlayer = other, toSlot = otherSlot;
        SET_LOCATION(linkTo, (unsigned char)toPlayer, (unsigned char)toSlot, 0);
        SET_LOCATION(linkFrom, (unsigned char)fromPlayer, (unsigned char)fromSlot, 0);
        Ov002_SetDuelEffectLocations(EFFECTS, linkFrom, linkTo);
        return 1;
    }

    case SCREEN_NEGATION: {
        int player = (int)args.values[0], area = (int)args.values[1], index = (int)args.values[2];
        SELECT(player, area, index);
        START_EFFECT(DUEL_EFFECT_NEGATION, 0);
        return 1;
    }

    case SCREEN_REMOVAL: {
        int *values = &args.values[0];
        int area = (unsigned char)values[1], index = (unsigned char)((u16)values[1] >> 8);
        int cardId = gOv002_DuelCardRecords[values[2]].id;
        SELECT(values[0], area, index);
        int side = values[0];
        unsigned char zone = area, offset = index;
        SET_LOCATION(unusedTo, 0, 0, 0);
        SET_LOCATION(removed, (u16)side, (unsigned char)zone, (unsigned char)offset);
        Ov002_SetDuelEffectLocations(EFFECTS, removed, unusedTo);
        START_EFFECT(DUEL_EFFECT_REMOVAL, 0);
        SET_CARD(cardId);
        return 1;
    }

    case SCREEN_INVALIDATE_CARD_INFO:
        gOv002_CardInfo.dirty = 1;
        data_ov002_022d1830.id = 0xffff;
        BOARD.unk618 = -1;
        BOARD.attackerMask = -1;
        return 1;

    case SCREEN_TURN_COUNTER: {
        int *values = &args.values[0];
        int cardId = gOv002_DuelCardRecords[values[2]].id;
        SELECT((unsigned char)values[0], (unsigned char)((u16)values[0] >> 8), 0);
        START_EFFECT(DUEL_EFFECT_TURN_COUNTER, values[1]);
        SET_CARD(cardId);
        return 1;
    }

    case SCREEN_COUNTER: {
        unsigned int packed = (unsigned)args.values[0];
        int delta = (int)args.values[1];
        int player = (unsigned char)packed, slot = (unsigned char)((u16)packed >> 8);
        int magnitude = delta >= 0 ? delta : -delta;
        int decrease = delta < 0 ? 1 : 0;
        int count = 0, type = 0;
        switch (*(u16 *)(gOv002_CommandQueue + 6)) {
        case 0:
            count = Ov002_GetSlotSpellCounterCount(player, slot);
            break;
        case 1:
            count = Ov002_GetUncappedSlotCounterCount(player, slot);
            type = 1;
            break;
        case MAGIC_REFLECTOR_COUNTER:
            count = Ov002_CountMagicReflectorCounters(player, slot);
            type = 2;
            break;
        }
        if (magnitude >= 256) {
            magnitude = 255;
        }
        if (count >= 256) {
            count = 255;
        }
        SELECT(player, slot, 0);
        START_EFFECT(DUEL_EFFECT_COUNTER, (u16)((unsigned char)magnitude |
                ((unsigned char)decrease << 8)) | ((unsigned)(u16)((unsigned char)count |
                ((unsigned char)type << 8)) << 16));
        return 1;
    }

    case SCREEN_SUMMON: {
        int *values = &args.values[0];
        u16 cardId = gOv002_DuelCardRecords[values[2]].id;
        SELECT(values[0], values[1], 0);
        BANNER(BANNER_PICTURE, 3);
        START_EFFECT(DUEL_EFFECT_SUMMON, 0);
        Card_SetDuelUseMark(cardId, 1);
        if (values[0] == gOv002_DuelInfo.player && Ov002_IsCurrentSpiritCard(cardId)) {
            SCENE.unkCC = 1;
        }
        return 1;
    }

    case SCREEN_SPECIAL_SUMMON: {
        summon = *(Ov002BoardLocation *)&args.values[0];
        u16 cardId = gOv002_DuelCardRecords[args.values[1]].id;
        int player = summon.player;
        SELECT(player, summon.area, 0);
        BANNER(BANNER_PICTURE, 4);
        START_EFFECT(DUEL_EFFECT_SUMMON, summon.faceUp ? 1 : 2);
        Card_SetDuelUseMark(cardId, 1);
        if (player == gOv002_DuelInfo.player && Ov002_IsCurrentSpiritCard(cardId)) {
            SCENE.unkCC = 1;
        }
        if (player == (gOv002_DuelInfo.player ^ 1)) {
            if (cardId == URIA_LORD_OF_SEARING_FLAMES ||
                    (unsigned int)cardId == HAMON_LORD_OF_STRIKING_THUNDER ||
                    cardId == RAVIEL_LORD_OF_PHANTASMS) {
                *(int *)(gSharedState + 0xbb8) = 1;
            }
        }
        return 1;
    }

    case SCREEN_FUSION: {
        int *values = &args.values[0];
        int cardId = gOv002_DuelCardRecords[values[1]].id;
        START_EFFECT(DUEL_EFFECT_FUSION, values[2]);
        SET_CARD(cardId);
        return 1;
    }

    case SCREEN_SURRENDER: {
        int player = (int)args.values[0];
        BANNER(BANNER_SURRENDER, player);
        return 1;
    }

    case SCREEN_COIN_TOSS: {
        int *values = &args.values[0];
        unsigned int choices = values[1], results = values[2];
        START_EFFECT(DUEL_EFFECT_COIN_TOSS, (u16)(int)(unsigned char)choices |
                ((unsigned)(u16)((unsigned char)((u16)choices >> 8) | ((unsigned char)results <<
                8)) << 16));
        return 1;
    }

    case SCREEN_DIE_ROLL: {
        int *values = &args.values[0];
        START_EFFECT(DUEL_EFFECT_DIE_ROLL, values[2]);
        return 1;
    }

    case SCREEN_FRIENDSHIP: {
        int *values = &args.values[0];
        START_EFFECT(DUEL_EFFECT_HANDSHAKE, values[1]);
        return 1;
    }

    case SCREEN_EXODIA:
        START_EFFECT(DUEL_EFFECT_EXODIA, 0);
        return 1;

    case SCREEN_DESTINY_BOARD: {
        int *values = &args.values[0];
        unsigned int packed = values[2];
        int ordinal = (unsigned char)packed;
        if ((unsigned char)((u16)packed >> 8)) {
            ordinal = 5;
        }
        START_EFFECT(DUEL_EFFECT_DESTINY_BOARD, ordinal);
        return 1;
    }

    case SCREEN_FINAL_COUNTDOWN:
        START_EFFECT(DUEL_EFFECT_FINAL_COUNTDOWN, 0);
        return 1;

    case SCREEN_FIELD_SPELL: {
        int *values = &args.values[0];
        START_EFFECT(DUEL_EFFECT_FIELD_SPELL, 0);
        SET_CARD(values[0]);
        Ov002_LoadFieldSpellBackground(&BOARD, values[0]);
        return 1;
    }

    case SCREEN_TIME_NOTICE: {
        int notice = (int)args.values[0];
        int mode = -1;
        switch (notice) {
        case 0:
            if (*(int *)(gSharedState + 0xbb4) > 0) {
                *(int *)(gSharedState + 0xbb4) = 0;
                mode = BANNER_TIME_0;
            }
            break;
        case 1:
            mode = BANNER_TIME_1;
            break;
        case 2:
            mode = BANNER_TIME_2;
            break;
        }
        if (mode >= 0) {
            if (SCENE.cardText) {
                Ov002_SetCardTextView(0);
            }
            BANNER(mode, 0);
        }
        {
            int music = Ov002_ChooseDuelMusic();
            SCENE.music = music;
            Sound_PlayMusic(music, 1, 0, -1);
        }
        return 1;
    }

    case SCREEN_MUSIC: {
        int music = Ov002_ChooseDuelMusic();
        SCENE.music = music;
        Sound_PlayMusic(music, 1, 0, -1);
        return 1;
    }

    default:
        return 0;
    }
}
