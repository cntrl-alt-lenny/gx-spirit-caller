#include "../game/ov002_view.h"
#include "game/ov002_dialog.h"

extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern int Ov002_IsDuelBannerActive(Ov002Banner *banner);
extern int Ov002_IsBoardBusy(Ov002BoardView *board);
extern int Ov002_AreBoardCardsMoving(Ov002BoardEntries *field);
extern int Ov002_IsDuelStatusBusy(Ov002DuelStatus *status);
extern Ov002BoardView data_ov002_022d1330;
extern Ov002Dialog data_ov002_022d10dc;
extern char data_ov002_022d1a9c[];

#define EFFECT_MODE (*(int *)(data_ov002_022d1a9c + 0xc54))

int Ov002_IsScreenCommandBusy(int screen) {
    switch (screen) {
    case SCREEN_BOARD_MOVEMENT:
    case SCREEN_REVEAL_HAND:
    case SCREEN_FLIP_DECK_TOP:
    case SCREEN_SWAP_CARDS:
        return Ov002_AreBoardCardsMoving(&data_ov002_022d1330.entries);
    case SCREEN_SHUFFLE_HAND:
        return Ov002_AreBoardCardsMoving(&data_ov002_022d1330.entries) ||
                EFFECT_MODE == DUEL_EFFECT_HAND_SHUFFLE;
    case SCREEN_SELECT_CARDS:
        return data_ov002_022d19bc.active;
    case SCREEN_PROMPT:
    case SCREEN_CARD_LIST:
        return Ov002_IsDialogBlocking(&data_ov002_022d10dc);
    case SCREEN_SET_LIFE:
    case SCREEN_CHANGE_LIFE:
        return Ov002_IsDuelStatusBusy(&data_ov002_022d1a18);
    case SCREEN_PHASE:
    case SCREEN_NEXT_TURN:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320) ||
                Ov002_IsDuelStatusBusy(&data_ov002_022d1a18);
    case SCREEN_DUEL_START:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320) ||
                EFFECT_MODE == DUEL_EFFECT_START_DELAY;
    case SCREEN_RESULT:
        return Ov002_IsDuelStatusBusy(&data_ov002_022d1a18) || EFFECT_MODE == DUEL_EFFECT_RESULT;
    case SCREEN_ACTIVATION:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320) ||
                EFFECT_MODE == DUEL_EFFECT_ACTIVATION;
    case SCREEN_DESTRUCTION:
        return EFFECT_MODE == DUEL_EFFECT_DESTRUCTION;
    case SCREEN_BATTLE_DESTRUCTION:
        return EFFECT_MODE == DUEL_EFFECT_BATTLE_DESTRUCTION;
    case SCREEN_PLACEMENT:
        return EFFECT_MODE == DUEL_EFFECT_PLACEMENT;
    case SCREEN_SLOT_LINK:
        return EFFECT_MODE == DUEL_EFFECT_SLOT_LINK;
    case SCREEN_NEGATION:
        return EFFECT_MODE == DUEL_EFFECT_NEGATION;
    case SCREEN_REMOVAL:
        return EFFECT_MODE == DUEL_EFFECT_REMOVAL;
    case SCREEN_CHANGE_POSITION:
        return Ov002_AreBoardCardsMoving(&data_ov002_022d1330.entries) ||
                EFFECT_MODE == DUEL_EFFECT_REVEAL;
    case SCREEN_MOVE_CARD:
        return Ov002_AreBoardCardsMoving(&data_ov002_022d1330.entries) ||
                EFFECT_MODE == DUEL_EFFECT_CARD_MOVE;
    case SCREEN_TURN_COUNTER:
        return EFFECT_MODE == DUEL_EFFECT_TURN_COUNTER;
    case SCREEN_COUNTER:
        return EFFECT_MODE == DUEL_EFFECT_COUNTER;
    case SCREEN_SHUFFLE_DECK:
        return EFFECT_MODE == DUEL_EFFECT_DECK_SHUFFLE;
    case SCREEN_SHUFFLE_MONSTERS:
        return EFFECT_MODE == DUEL_EFFECT_MONSTER_SHUFFLE;
    case SCREEN_BATTLE_DAMAGE:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320) ||
                EFFECT_MODE == DUEL_EFFECT_BATTLE_DAMAGE;
    case SCREEN_SUMMON:
    case SCREEN_SPECIAL_SUMMON:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320) || EFFECT_MODE == DUEL_EFFECT_SUMMON;
    case SCREEN_FUSION:
        return EFFECT_MODE == DUEL_EFFECT_FUSION;
    case SCREEN_SURRENDER:
    case SCREEN_TIME_NOTICE:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320);
    case SCREEN_COIN_TOSS:
        return EFFECT_MODE == DUEL_EFFECT_COIN_TOSS;
    case SCREEN_DIE_ROLL:
        return EFFECT_MODE == DUEL_EFFECT_DIE_ROLL;
    case SCREEN_FRIENDSHIP:
        return EFFECT_MODE == DUEL_EFFECT_HANDSHAKE;
    case SCREEN_EXODIA:
        return EFFECT_MODE == DUEL_EFFECT_EXODIA;
    case SCREEN_DESTINY_BOARD:
        return EFFECT_MODE == DUEL_EFFECT_DESTINY_BOARD;
    case SCREEN_FINAL_COUNTDOWN:
        return EFFECT_MODE == DUEL_EFFECT_FINAL_COUNTDOWN;
    case SCREEN_FIELD_SPELL:
        return EFFECT_MODE == DUEL_EFFECT_FIELD_SPELL;
    case SCREEN_RESOLVE_LINK:
        return Ov002_IsDuelBannerActive(&data_ov002_022d1320) ||
                Ov002_IsBoardBusy(&data_ov002_022d1330);
    case SCREEN_USE_TRIBUTE:
    case SCREEN_USE_MATERIAL:
        return EFFECT_MODE == DUEL_EFFECT_MATERIAL;
    default:
        return Ov002_IsBoardBusy(&data_ov002_022d1330);
    }
}
