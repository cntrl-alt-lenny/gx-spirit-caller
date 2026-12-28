#include "../game/ov002_animation.h"
#include "../game/ov002_view.h"
#include "../game/ov002_dialog.h"

extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern int Ov002_IsDuelBannerActive(Ov002Banner *banner);
extern int Ov002_IsBoardBusy(Ov002BoardView *board);
extern int Ov002_AreBoardCardsMoving(Ov002BoardEntries *board);
extern int Ov002_IsDuelStatusBusy(Ov002DuelStatus *status);
extern Ov002BoardView gOv002_BoardView;
extern Ov002Dialog gOv002_Dialog;
extern Ov002Animation gOv002_DuelEffects;

/* Whether the part of the screen that the command uses is still busy. A number without a case here
 * asks about the board, also if no command has that number. */
int Ov002_IsScreenCommandBusy(int screen) {
    switch (screen) {
    case SCREEN_BOARD_MOVEMENT:
    case SCREEN_REVEAL_HAND:
    case SCREEN_FLIP_DECK_TOP:
    case SCREEN_SWAP_CARDS:
        return Ov002_AreBoardCardsMoving(&gOv002_BoardView.entries);
    case SCREEN_SHUFFLE_HAND:
        return Ov002_AreBoardCardsMoving(&gOv002_BoardView.entries) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_HAND_SHUFFLE;
    case SCREEN_SELECT_CARDS:
        return gOv002_ActionMenu.active;
    case SCREEN_PROMPT:
    case SCREEN_CARD_LIST:
        return Ov002_IsDialogBlocking(&gOv002_Dialog);
    case SCREEN_SET_LIFE:
    case SCREEN_CHANGE_LIFE:
        return Ov002_IsDuelStatusBusy(&gOv002_DuelStatus);
    case SCREEN_PHASE:
    case SCREEN_NEXT_TURN:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner) ||
                Ov002_IsDuelStatusBusy(&gOv002_DuelStatus);
    case SCREEN_DUEL_START:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_START_DELAY;
    case SCREEN_RESULT:
        return Ov002_IsDuelStatusBusy(&gOv002_DuelStatus) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_RESULT;
    case SCREEN_ACTIVATION:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_ACTIVATION;
    case SCREEN_DESTRUCTION:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_DESTRUCTION;
    case SCREEN_BATTLE_DESTRUCTION:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_BATTLE_DESTRUCTION;
    case SCREEN_PLACEMENT:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_PLACEMENT;
    case SCREEN_SLOT_LINK:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_SLOT_LINK;
    case SCREEN_NEGATION:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_NEGATION;
    case SCREEN_REMOVAL:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_REMOVAL;
    case SCREEN_CHANGE_POSITION:
        return Ov002_AreBoardCardsMoving(&gOv002_BoardView.entries) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_REVEAL;
    case SCREEN_MOVE_CARD:
        return Ov002_AreBoardCardsMoving(&gOv002_BoardView.entries) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_CARD_MOVE;
    case SCREEN_TURN_COUNTER:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_TURN_COUNTER;
    case SCREEN_COUNTER:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_COUNTER;
    case SCREEN_SHUFFLE_DECK:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_DECK_SHUFFLE;
    case SCREEN_SHUFFLE_MONSTERS:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_MONSTER_SHUFFLE;
    case SCREEN_BATTLE_DAMAGE:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_BATTLE_DAMAGE;
    case SCREEN_SUMMON:
    case SCREEN_SPECIAL_SUMMON:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner) ||
                gOv002_DuelEffects.mode == DUEL_EFFECT_SUMMON;
    case SCREEN_FUSION:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_FUSION;
    case SCREEN_SURRENDER:
    case SCREEN_TIME_NOTICE:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner);
    case SCREEN_COIN_TOSS:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_COIN_TOSS;
    case SCREEN_DIE_ROLL:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_DIE_ROLL;
    case SCREEN_FRIENDSHIP:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_HANDSHAKE;
    case SCREEN_EXODIA:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_EXODIA;
    case SCREEN_DESTINY_BOARD:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_DESTINY_BOARD;
    case SCREEN_FINAL_COUNTDOWN:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_FINAL_COUNTDOWN;
    case SCREEN_FIELD_SPELL:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_FIELD_SPELL;
    case SCREEN_RESOLVE_LINK:
        return Ov002_IsDuelBannerActive(&gOv002_DuelBanner) ||
                Ov002_IsBoardBusy(&gOv002_BoardView);
    case SCREEN_USE_TRIBUTE:
    case SCREEN_USE_MATERIAL:
        return gOv002_DuelEffects.mode == DUEL_EFFECT_MATERIAL;
    default:
        return Ov002_IsBoardBusy(&gOv002_BoardView);
    }
}
