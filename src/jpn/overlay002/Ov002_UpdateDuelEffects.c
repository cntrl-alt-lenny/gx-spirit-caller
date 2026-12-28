#include "../game/ov002_turn.h"
#include "../game/ov002_view.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_dialog.h"
#include "../game/ov002_field.h"
#include "game/card_ids.h"
#include "../game/script_player.h"
#include <nitro/mi.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

typedef unsigned int u32;
typedef unsigned short u16;
#include "../game/ov002_animation.h"
typedef Ov002EffectPoint Vec;
typedef struct Obj Obj;
typedef struct { Ov002PileView piles[4]; } Player;

#include "../game/card_monster.h"
#include "../game/script_objects.h"
typedef struct {short neighbour[2], order;} Zone;
/* How a card is drawn in the detail view, and in the pop-up over the field. */
typedef struct {
    short id, kind, sub, x, y, z, tx, ty, tz, scale, pad20;
    char pad22;
    unsigned char frame;
} Detail;
typedef struct {
    short id, kind, scale, angle, x, y, z, rx, ry, rz;
    char pad20[12];
    int frame;
} Popup;
extern Zone gOv002_AreaNeighbours[];
extern char gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[];
extern char data_ov002_022ccf0c[]; /* Format for the numbered picture paths below. */
extern int gOv002_Duel_DuelKind;
extern Ov002Dialog gOv002_Dialog;
extern Ov002BoardView gOv002_BoardView;
extern Ov002SpriteEffect gOv002_SpriteEffects[];
extern int Script_GetCameraVectors(ScriptCamera *src, ScriptVec *, ScriptVec *,
        ScriptVec *);
struct ScriptModel;
extern int Script_IsModelReady(struct ScriptModel *model);
extern int CardText_IsVisible(void);
extern int Card_IsToon(int id);
extern int Sound_FadeOut(unsigned int id, int frames);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern Ov002BoardCard *Ov002_ScrollToHandCardEntry(Ov002HandView *hand, int index);
extern int Ov002_IsDialogVisible(Ov002Dialog *dialog);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern int Ov002_IsCursorOnOpponentCard(Ov002BoardMarkers *self);
extern int Ov002_GetBoardCursorAlpha(Ov002BoardMarkers *self);
struct Ov002Animation;
extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area,
        int index, Ov002EffectPoint *out);
extern int Ov002_MakeMiniMonsterPath(Ov002Animation *effects, int id, int attackPosition,
        int opposing, char *out, int player, int slotOrForced);
extern CardMonster *Ov002_GetCardViewInfo(void *unused, int id, int allowFallback, int player,
        int slot);
extern void *Ov002_GetSummonView(int unused, int cardId, int allowFallback, int player, int slot);
extern int Ov002_GetFieldSpellSound(int cardId);
#define GET(p,k,i) Script_FindObject((p)->main,k,i)
#define SUBGET(p,k,i) Script_FindObject((p)->sub,k,i)
#define SET(h,k,v) ScriptObject_SetValue(h,k,v)
extern int Ov002_UpdateSummonEffect(Ov002Animation *effects);
extern int Ov002_UpdateBattleDamageEffect(Ov002Animation *self);
extern int Ov002_UpdateBattleDestructionEffect(Ov002Animation *self);
extern int Ov002_UpdatePlacementEffect(Ov002Animation *self);
extern int Ov002_UpdateActivationEffect(Ov002Animation *self);
extern int Ov002_UpdateSlotLinkEffect(Ov002Animation *self);
extern int Ov002_UpdateMaterialEffect(Ov002Animation *self);
extern int Ov002_UpdateNegationEffect(Ov002Animation *self);
extern int Ov002_UpdateRemovalEffect(Ov002Animation *self);
extern int Ov002_UpdateDestructionEffect(Ov002Animation *self);
extern int Ov002_UpdateRevealEffect(Ov002Animation *self);
extern int Ov002_UpdateCardMoveEffect(Ov002Animation *self);
extern int Ov002_UpdateCounterEffect(Ov002Animation *self);
extern int Ov002_UpdateTurnCounterEffect(Ov002Animation *self);
extern int Ov002_UpdateFieldSpellEffect(Ov002Animation *self);
extern int Ov002_UpdateFusionEffect(Ov002Animation *self);
extern int Ov002_UpdateExodiaEffect(Ov002Animation *self);
extern int Ov002_UpdateDestinyBoardEffect(Ov002Animation *self);
extern int Ov002_UpdateFinalCountdownEffect(Ov002Animation *self);
extern int Ov002_UpdateDeckShuffleEffect(Ov002Animation *self);
extern int Ov002_UpdateHandShuffleEffect(Ov002Animation *self);
extern int Ov002_UpdateMonsterShuffleEffect(Ov002Animation *self);
extern int Ov002_UpdateDieRollEffect(Ov002Animation *self);
extern int Ov002_UpdateCoinTossEffect(Ov002Animation *self);
extern int Ov002_UpdateHandshakeEffect(Ov002Animation *self);
extern int Ov002_UpdateDuelStartDelay(Ov002Animation *self);
extern int Ov002_UpdateDuelResultEffect(Ov002Animation *self);

static inline int sameZone(Ov002BoardLocation *a, Ov002BoardLocation *b) {
    return a->player == b->player && a->area == b->area;
}

static inline int effectActive(int id) {
    Ov002SpriteEffect *effect = gOv002_SpriteEffects;
    int n;

    for (n = 0; n < SPRITE_EFFECT_SLOTS; effect++, n++) {
        if (effect->script && effect->effectId == id) {
            return 1;
        }
    }
    return 0;
}

static inline int shownCards(Ov002HandView *hand) {
    return hand->count >= HAND_WINDOW ? HAND_WINDOW : hand->count;
}

static inline int anyEffect(void) {
    int n;

    for (n = 0; n < SPRITE_EFFECT_SLOTS; n++) {
        if (gOv002_SpriteEffects[n].script) {
            return 1;
        }
    }
    return 0;
}

/* Advance the current effect before updating the card pictures and camera. */
void Ov002_UpdateDuelEffects(Ov002Animation *self) {
    Ov002BoardMarkers *board = &gOv002_BoardView.markers;
    Vec pos;
    ScriptVec camera;
    Vec tmp, other;
    Ov002BoardLocation selected, adjacent, packed;
    Ov002BoardCard *card;
    int ready;
    ScriptCamera *scene;
    long slot; /* Using int changes the stack layout. */
    int statResult;
    Ov002HandView *handList;
    int show, canSee;
    int previousMode;
    int category;
    int owner;
    int i;
    Ov002Picture *item;
    int previousFlags;
    int player, selectedArea, index;
    int id, localHand, hand, face;
    int handCount;
    int j;
    void *handle;
    int flags;

    previousMode = self->mode;
    switch (self->mode) {
    case DUEL_EFFECT_SUMMON:
    case DUEL_EFFECT_BATTLE_DAMAGE:
    case DUEL_EFFECT_BATTLE_DESTRUCTION:
    case DUEL_EFFECT_PLACEMENT:
    case DUEL_EFFECT_ACTIVATION:
    case DUEL_EFFECT_SLOT_LINK:
    case DUEL_EFFECT_MATERIAL:
    case DUEL_EFFECT_NEGATION:
    case DUEL_EFFECT_REMOVAL:
    case DUEL_EFFECT_DESTRUCTION:
    case DUEL_EFFECT_REVEAL:
    case DUEL_EFFECT_TURN_COUNTER:
    case DUEL_EFFECT_DECK_SHUFFLE:
        selected = self->selected;
        break;
    default:
        /* Only the low 14 bits identify the card. Bit 14 is cursor visibility. */
        selected = board->cursor.location;
        break;
    }
    index = selected.index;
    selectedArea = selected.area;
    player = selected.player;
    Ov002_GetDuelEffectPosition(self, player, selectedArea, index, &pos);
    card = Ov002_FetchBoardCardEntry(&board->entries, player, selectedArea, index);
    id = card ? card->cardId : 0;
    localHand = selected.player == DUEL_INFO.localPlayer && selected.area == HAND ? 1 : 0;
    hand = selected.area == HAND ? 1 : 0;
    face = selected.area <= 4 && card && card->active && card->location.faceUp ? 1 : 0;
    scene = Script_FindObject(self->main, 1, 0);
    Script_GetCameraVectors(scene, &camera, 0, 0);
    ready = Script_IsModelReady(Script_FindObject(self->sub, 3, 10));
    switch (self->mode) {
    case DUEL_EFFECT_SUMMON:
        Ov002_UpdateSummonEffect(self);
        break;
    case DUEL_EFFECT_BATTLE_DAMAGE:
        Ov002_UpdateBattleDamageEffect(self);
        break;
    case DUEL_EFFECT_BATTLE_DESTRUCTION:
        Ov002_UpdateBattleDestructionEffect(self);
        break;
    case DUEL_EFFECT_PLACEMENT:
        Ov002_UpdatePlacementEffect(self);
        break;
    case DUEL_EFFECT_ACTIVATION:
        Ov002_UpdateActivationEffect(self);
        break;
    case DUEL_EFFECT_SLOT_LINK:
        Ov002_UpdateSlotLinkEffect(self);
        break;
    case DUEL_EFFECT_MATERIAL:
        Ov002_UpdateMaterialEffect(self);
        break;
    case DUEL_EFFECT_NEGATION:
        Ov002_UpdateNegationEffect(self);
        break;
    case DUEL_EFFECT_REMOVAL:
        Ov002_UpdateRemovalEffect(self);
        break;
    case DUEL_EFFECT_DESTRUCTION:
        Ov002_UpdateDestructionEffect(self);
        break;
    case DUEL_EFFECT_REVEAL:
        Ov002_UpdateRevealEffect(self);
        break;
    case DUEL_EFFECT_CARD_MOVE:
        Ov002_UpdateCardMoveEffect(self);
        break;
    case DUEL_EFFECT_COUNTER:
        Ov002_UpdateCounterEffect(self);
        break;
    case DUEL_EFFECT_TURN_COUNTER:
        Ov002_UpdateTurnCounterEffect(self);
        break;
    case DUEL_EFFECT_FIELD_SPELL:
        Ov002_UpdateFieldSpellEffect(self);
        break;
    case DUEL_EFFECT_FUSION:
        Ov002_UpdateFusionEffect(self);
        break;
    case DUEL_EFFECT_EXODIA:
        Ov002_UpdateExodiaEffect(self);
        break;
    case DUEL_EFFECT_DESTINY_BOARD:
        Ov002_UpdateDestinyBoardEffect(self);
        break;
    case DUEL_EFFECT_FINAL_COUNTDOWN:
        Ov002_UpdateFinalCountdownEffect(self);
        break;
    case DUEL_EFFECT_DECK_SHUFFLE:
        Ov002_UpdateDeckShuffleEffect(self);
        break;
    case DUEL_EFFECT_HAND_SHUFFLE:
        Ov002_UpdateHandShuffleEffect(self);
        break;
    case DUEL_EFFECT_MONSTER_SHUFFLE:
        Ov002_UpdateMonsterShuffleEffect(self);
        break;
    case DUEL_EFFECT_DIE_ROLL:
        Ov002_UpdateDieRollEffect(self);
        break;
    case DUEL_EFFECT_COIN_TOSS:
        Ov002_UpdateCoinTossEffect(self);
        break;
    case DUEL_EFFECT_HANDSHAKE:
        Ov002_UpdateHandshakeEffect(self);
        break;
    case DUEL_EFFECT_START_DELAY:
        Ov002_UpdateDuelStartDelay(self);
        break;
    case DUEL_EFFECT_RESULT:
        Ov002_UpdateDuelResultEffect(self);
        break;
    }
    if (self->waiting && !self->hideTicks) {
        int i, j;
        void *handle;
        int alpha;
        for (i = 0; i < 2; i++) {
            Ov002BoardLocation *current = &self->current[i];
            Ov002BoardLocation *last = &self->last[i];
            int offset = i * (int)sizeof(Ov002Picture);
            if (self->tasks[i]) {
                if (self->tasks[i] != (Script *)-1 && Script_IsOpen(self->tasks[i])) {
                    if ((((self->mode == DUEL_EFFECT_DESTRUCTION ||
                            self->mode == DUEL_EFFECT_REMOVAL ||
                            self->mode == DUEL_EFFECT_MATERIAL ||
                            previousMode == DUEL_EFFECT_CARD_MOVE) && sameZone(&self->from,
                            current))) || self->mode == DUEL_EFFECT_EXODIA) {
                        Script_Close(self->tasks[i]);
                        self->tasks[i] = (Script *)-1;
                        current->player = (u16)i;
                        current->area = 31;
                        last->player = self->from.player;
                        last->area = self->from.area;
                    } else {
                        if (self->mode == DUEL_EFFECT_ACTIVATION && effectActive(48) &&
                                sameZone(&self->selected, current)) {
                            alpha = 0;
                        } else {
                            alpha = 31;
                        }
                        handle = Script_FindObject(self->tasks[i], 3, 2);
                        SET(handle, 11, alpha);
                    }
                }
            } else {
                if ((((self->mode == DUEL_EFFECT_DESTRUCTION || self->mode == DUEL_EFFECT_REMOVAL ||
                        self->mode == DUEL_EFFECT_MATERIAL ||
                        previousMode == DUEL_EFFECT_CARD_MOVE) && sameZone(&self->from,
                        current))) || self->mode == DUEL_EFFECT_EXODIA) {
                    self->tasks[i] = (Script *)-1;
                    last->player = self->from.player;
                    last->area = self->from.area;
                    self->waiting = 0;
                } else if (!self->tasks[i]) {
                    for (j = 0; j < 10; j++) {
                        int side = j / MONSTER_SLOTS, slot = j % MONSTER_SLOTS;
                        Ov002BoardCard *boardCard;
                        if (i == 1 && side == self->current[0].player &&
                                self->current[0].area == slot) {
                            continue;
                        }
                        if (side == self->last[0].player && self->last[0].area == slot) {
                            continue;
                        }
                        if (side == self->last[1].player && self->last[1].area == slot) {
                            continue;
                        }
                        boardCard = Ov002_FetchBoardCardEntry(&board->entries, side, slot, 256);
                        if (!boardCard || !boardCard->active) {
                            continue;
                        }
                        Ov002_GetDuelEffectPosition(self, side, slot, 0, &tmp);
                        self->tasks[i] = Ov002_StartSpriteEffect(gOv002_SpriteEffects, 50, i,
                                &tmp.x, 0);
                        packed.player = (u16)side;
                        packed.area = (u16)slot;
                        packed.index = 0;
                        packed.faceUp = 0;
                        packed.battlePosition = 0;
                        self->current[i] = packed;
                        /* self->effects[i+3].path; the member form does not match. */
                        sprintf((char *)self->effects + (offset + 3 * (int)sizeof(Ov002Picture)),
                                gOv002_CardPictureNameFormat,
                                boardCard->cardId);
                        sprintf(self->effects[2].path, gOv002_SharedCardEffectPath);
                        self->waiting = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!self->waiting) {
        int found = 0, i, j;
        for (i = 0; i < 2; i++) {
            for (j = 0; j <= 4; j++) {
                Ov002BoardCard *boardCard = Ov002_FetchBoardCardEntry(&board->entries, i, j, 256);
                if (boardCard && boardCard->active) {
                    found = 1;
                    break;
                }
            }
        }
        if (!found) {
            Ov002BoardLocation *current = self->current, *last = self->last;
            for (i = 0; i < 2; i++, current++, last++) {
                self->tasks[i] = 0;
                current->player = (u16)i;
                current->area = 31;
                last->player = (u16)i;
                last->area = 31;
            }
        }
    }
    if (self->recovery > 0) {
        self->recovery--;
    }
    if (self->hideTicks > 0) {
        self->hideTicks--;
    }
    if (self->hideCardTicks > 0) {
        self->hideCardTicks--;
    }
    if (self->soundDelay > 0) {
        if (--self->soundDelay == 0) {
            Sound_FadeOut(Ov002_GetFieldSpellSound(self->fieldSoundCard), 480);
            Sound_SetVolume(gOv002_DuelScene.music, 127, 480);
        }
    }
    if (self->moveDelay > 0) {
        self->moveDelay--;
    }
    if (selected.player != self->previous.player || selected.area != self->previous.area ||
            selected.index != self->previous.index) {
        self->cursorDelay = 3;
    }
    if (self->cursorDelay > 0) {
        self->cursorDelay--;
    }
    if (!(Script_GetSharedValue(0) & 1)) {
        int z, y2, z2, x, y, flags;
        int mode;
        self->previous = selected;
        self->faceUpView = 0;
        self->hideDetail = 0;
        mode = self->mode;
        if (mode == DUEL_EFFECT_SUMMON && self->popupActive) {
            x = pos.x;
            y = pos.y;
            z = pos.z;
            y2 = y;
            z2 = z;
        } else if (mode == DUEL_EFFECT_NONE && !self->recovery && !self->hideTicks &&
                self->battleActive) {
            x = 0;
            y = 0;
            z = -32;
            y2 = 192;
            z2 = 192;
            self->hideDetail = 1;
        } else if ((mode == DUEL_EFFECT_ACTIVATION || mode == DUEL_EFFECT_TURN_COUNTER) &&
                self->outsideBoard) {
            x = 0;
            y = 0;
            z = 32;
            y2 = 192;
            z2 = 288;
            self->hideDetail = 1;
        } else if (mode == DUEL_EFFECT_BATTLE_DAMAGE || mode == DUEL_EFFECT_BATTLE_DESTRUCTION ||
                mode == DUEL_EFFECT_ACTIVATION || mode == DUEL_EFFECT_SLOT_LINK ||
                mode == DUEL_EFFECT_DESTRUCTION || mode == DUEL_EFFECT_REVEAL ||
                (mode == DUEL_EFFECT_COUNTER && !self->counterKind) ||
                mode == DUEL_EFFECT_TURN_COUNTER || (mode == DUEL_EFFECT_SUMMON &&
                        self->focusSummon) ||
                self->sameZone || (self->battleActive && mode != DUEL_EFFECT_DECK_SHUFFLE)) {
            int high = mode == DUEL_EFFECT_ACTIVATION && self->selected.area == GRAVE ? 1 : 0;
            x = pos.x;
            y = pos.y + (high ? 56 : 40);
            z = pos.z - 48;
            y2 = pos.y + (high ? 56 : 40);
            z2 = pos.z + 64;
        } else if (mode == DUEL_EFFECT_COUNTER) {
            x = pos.x;
            y = pos.y + 24;
            y2 = pos.y + 32;
            z = pos.z - 48;
            z2 = pos.z + 64;
        } else if (mode == DUEL_EFFECT_REMOVAL) {
            x = pos.x;
            y = pos.y + 96;
            z = pos.z - 48;
            y2 = y;
            z2 = pos.z + 96;
        } else if (face && !(mode == DUEL_EFFECT_SUMMON && !self->showDetail) &&
                mode != DUEL_EFFECT_MONSTER_SHUFFLE) {
            if (self->closeUpTicks >= 30) {
                x = pos.x;
                y = 52;
                z = pos.z - 64;
                z2 = pos.z + 40;
                y2 = 76;
            } else {
                x = pos.x;
                y = 32;
                z = pos.z - 48;
                z2 = pos.z + 56;
                y2 = 56;
            }
            self->faceUpView = 1;
        } else if (localHand) {
            x = pos.x;
            y = 16;
            z = pos.z - 64;
            z2 = pos.z + 88;
            y2 = 88;
        } else if (hand) {
            x = pos.x;
            y = 16;
            z = pos.z - 64;
            z2 = pos.z + 110;
            y2 = 62;
        } else {
            x = pos.x;
            y = pos.y;
            z = pos.z - 64;
            z2 = pos.z + 96;
            y2 = 96;
        }
        SET(scene, 0, x);
        SET(scene, 1, y);
        SET(scene, 2, z);
        SET(scene, 3, x);
        SET(scene, 4, y2);
        SET(scene, 5, z2);
        flags = Script_GetSharedValue(0) | 1;
        if (self->hideDetail) {
            flags |= 2;
        } else {
            flags &= ~2;
        }
        Script_SetSharedValue(0, flags);
    }
    if (self->faceUpView && (id == OBELISK_THE_TORMENTOR || id == SLIFER_THE_SKY_DRAGON ||
            id == THE_WINGED_DRAGON_OF_RA || (u32)(id - URIA_LORD_OF_SEARING_FLAMES) <= 2)) {
        self->closeUpTicks++;
    } else {
        self->closeUpTicks = 0;
    }
    int blend, target;
    target = Ov002_IsCursorOnOpponentCard(board);
    blend = Ov002_GetBoardCursorAlpha(board);
    for (int n = 0; n < 2; n++) {
        int scaled = (blend * 24) >> 8;
        void *handle;
        int flags, alpha;
        handle = GET(self, 3, n + 49);
        flags = 0;
        flags |= 3;
        if (selected.area == HAND) {
            flags |= 64;
            if (!CardText_IsVisible() || !Ov002_IsDialogVisible(&gOv002_Dialog)) {
                flags |= 8;
            }
        } else if (selected.area <= 4 || (selected.area >= 5 && selected.area <= 9)) {
            flags |= 128;
        }
        if (selected.area == HAND) {
            SET(handle, 3, pos.x);
            SET(handle, 4, pos.y);
            SET(handle, 5, pos.z + 1);
        } else {
            SET(handle, 3, pos.x);
            SET(handle, 4, pos.y + 2);
            SET(handle, 5, pos.z + 1);
        }
        SET(handle, 0, flags | 512);
        if (anyEffect() || self->mode != DUEL_EFFECT_NONE || self->battleActive != 0) {
            alpha = 0;
        } else if (n != target || blend < 0) {
            alpha = 0;
        } else {
            alpha = scaled;
        }
        SET(handle, 11, alpha);
    }
    /* The first sixteen pictures cover the two hands. Field and pile pictures follow. */
    for (owner = 0; owner < 2; owner++) {
        Ov002HandView *list = &board->entries.hands[owner];
        void *handle;
        int n, slot;
        handCount = shownCards(list);
        for (n = 0; n < handCount; n++) {
            Ov002BoardCard *boardCard;
            int start;
            int j, alpha;
            start = list->first;
            boardCard = (Ov002BoardCard *)Ov002_ScrollToHandCardEntry(list, n + start);
            slot = owner * 8 + n;
            item = &self->entries[slot];
            handle = GET(self, 3, slot);
            flags = 0;
            previousFlags = ScriptObject_GetValueThunk(handle, 1);
            flags |= 1;
            j = boardCard->location.faceUp ? boardCard->cardId : 0;
            if (previousFlags & 256) {
                item->cardId = j;
                previousFlags &= ~256;
            } else if (j != item->cardId) {
                sprintf(item->path, data_ov002_022ccf0c, j);
                flags |= 256;
            }
            Ov002_GetDuelEffectPosition(self, owner, HAND, n + start, &tmp);
            if (self->mode == DUEL_EFFECT_HAND_SHUFFLE && self->shufflePlayer == owner) {
                int y = tmp.y + (-64 * self->shuffleProgress) / 256;
                int sign = owner == DUEL_INFO.localPlayer ? 1 : -1;
                tmp.y = y;
                tmp.z += (40 * sign * self->shuffleProgress) / 256;
            }
            SET(handle, 3, tmp.x);
            SET(handle, 4, tmp.y);
            SET(handle, 5, tmp.z);
            SET(handle, 0, flags | 512);
            SET(handle, 1, previousFlags);
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->hideTicks > 0 ||
                    j == DUEL_EFFECT_FIELD_SPELL) {
                alpha = 0;
            } else if (owner == DUEL_INFO.localPlayer) {
                alpha = camera.z >> 4;
                if (j == DUEL_EFFECT_SUMMON || (j == DUEL_EFFECT_ACTIVATION &&
                        !self->outsideBoard) ||
                        j == DUEL_EFFECT_SLOT_LINK || j == DUEL_EFFECT_REMOVAL ||
                        j == DUEL_EFFECT_DESTRUCTION || self->hideCardTicks > 0 ||
                                j == DUEL_EFFECT_REVEAL ||
                        (j == DUEL_EFFECT_TURN_COUNTER && !self->outsideBoard) || (u32)(j -
                        DUEL_EFFECT_FUSION) <= 3) {
                    alpha = 0;
                } else if (alpha >= 272) {
                    alpha = 31;
                } else if (alpha <= 240) {
                    alpha = 0;
                } else {
                    alpha = ((alpha - 240) * 31) / 32;
                }
            } else if (owner != DUEL_INFO.localPlayer && hand && !localHand && (u32)(j -
                    DUEL_EFFECT_REMOVAL) <= 1) {
                alpha = 0;
            } else {
                alpha = 31;
            }
            SET(handle, 11, alpha);
        }
        for (; n < 8; n++) {
            Ov002Picture *item;
            void *handle;
            slot = owner * 8 + n;
            item = &self->entries[slot];
            item->path[0] = 0;
            item->cardId = -1;
            item->flags = 0;
            handle = GET(self, 3, slot);
            SET(handle, 0, 0);
            SET(handle, 1, 0);
        }
        for (i = 0; i < 16; i++) {
            Ov002BoardCard *boardCard;
            int special, monster;
            void *handle;
            int j, alpha;
            if (i == HAND) {
                continue;
            }
            switch (i) {
            case FIELD_SLOT:
                category = FIELD_SLOT;
                break;
            case EXTRA_DECK:
                category = EXTRA_DECK;
                break;
            case DECK:
                category = DECK;
                break;
            case GRAVE:
                category = GRAVE;
                break;
            case REMOVED:
                category = REMOVED;
                break;
            default:
                if (i >= 0 && i <= 4) {
                    category = i;
                } else if (i >= 5 && i <= 9) {
                    category = i;
                }
                break;
            }
            boardCard = Ov002_FetchBoardCardEntry(&board->entries, owner, category, 0);
            special = (u32)(category - 12) <= 3 ? 1 : 0;
            monster = category >= 0 && category <= 4 ? 1 : 0;
            slot = owner * 15 + 16 + i;
            if (i > HAND) {
                slot--;
            }
            item = &self->entries[slot];
            handle = GET(self, 3, slot);
            flags = 0;
            previousFlags = ScriptObject_GetValueThunk(handle, 1);
            if (boardCard->active) {
                flags |= 1;
                if (boardCard->location.battlePosition) {
                    flags |= 16;
                }
                j = boardCard->location.faceUp ? boardCard->cardId : 0;
                if (previousFlags & 256) {
                    item->cardId = j;
                    previousFlags &= ~256;
                } else if (j != item->cardId) {
                    sprintf(item->path, data_ov002_022ccf0c, j);
                    flags |= 256;
                }
                if (!(item->flags & 512) || (u32)(i - 12) <= 3) {
                    Ov002_GetDuelEffectPosition(self, owner, i, 0, &tmp);
                    SET(handle, 3, tmp.x);
                    SET(handle, 4, tmp.y);
                    SET(handle, 5, tmp.z);
                    flags |= 512;
                    item->flags |= 512;
                }
            } else {
                item->path[0] = 0;
                item->cardId = -1;
                item->flags = 0;
            }
            SET(handle, 0, flags);
            SET(handle, 1, previousFlags);
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->hideTicks > 0) {
                alpha = 0;
            } else if ((j == DUEL_EFFECT_ACTIVATION || j == DUEL_EFFECT_REMOVAL ||
                    j == DUEL_EFFECT_DESTRUCTION || self->hideCardTicks > 0 ||
                            (j == DUEL_EFFECT_REVEAL &&
                    !self->revealed) || (j == DUEL_EFFECT_TURN_COUNTER && !monster) ||
                    (j == DUEL_EFFECT_SUMMON && self->created)) && selected.player == owner &&
                    selected.area == category && !special) {
                alpha = 0;
            } else if (self->moveDelay > 0 && ((owner == self->from.player &&
                    self->from.area == category) || (owner == self->to.player &&
                    category == self->to.area)) && !special) {
                alpha = 0;
            } else if (j == DUEL_EFFECT_DECK_SHUFFLE && self->step == 2 && category == DECK) {
                alpha = 0;
            } else if (j == DUEL_EFFECT_MONSTER_SHUFFLE && self->hideMonsters &&
                    self->monsterPlayer == owner &&
                    (self->monsterMask & (1 << category))) {
                alpha = 0;
            } else {
                alpha = 31;
            }
            SET(handle, 11, alpha);
        }
    }
    int zone;
    Ov002BoardCard *boardCard;
    int area, k;
    for (k = 0; k < 3; k++) {
        int j, count, slot;
        void *handle;
        int flags, special, monster, alpha;
        int start;
        boardCard = 0;
        adjacent = selected;
        i = adjacent.player;
        handList = &board->entries.hands[i];
        owner = i;
        area = adjacent.area;
        index = adjacent.index;
        zone = (unsigned)area;
        if (area == HAND) {
            start = index - handList->first;
        } else {
            start = gOv002_AreaNeighbours[area].order;
        }
        slot = (k + start) % 3;
        item = &self->preview[slot];
        handle = GET(self, 3, slot + 46);
        flags = 0;
        previousFlags = ScriptObject_GetValueThunk(handle, 1);
        if (k == 0) {
            boardCard = card;
            Copy32(&pos, &other, 12);
        } else if (area == HAND) {
            int next = index + (k == 1 ? 1 : -1);
            if (next >= handList->first) {
                count = shownCards(handList);
                if (next - handList->first < count) {
                    adjacent.index = (u16)next;
                    index = adjacent.index;
                    area = adjacent.area;
                    i = adjacent.player;
                    boardCard = Ov002_FetchBoardCardEntry(&board->entries, i, area, index);
                    Ov002_GetDuelEffectPosition(self, i, area, index, &other);
                }
            }
        } else {
            zone = gOv002_AreaNeighbours[zone].neighbour[k == 1 ? 1 : 0];
            if (zone >= 0) {
                adjacent.area = (u16)zone;
                adjacent.index = 0;
                index = adjacent.index;
                area = adjacent.area;
                i = adjacent.player;
                boardCard = Ov002_FetchBoardCardEntry(&board->entries, i, area, index);
                Ov002_GetDuelEffectPosition(self, i, area, index, &other);
            }
        }
        if (boardCard && boardCard->active) {
            special = (u32)(zone - EXTRA_DECK) <= 3 ? 1 : 0;
            monster = zone >= 0 && zone <= 4 ? 1 : 0;
            flags |= 5;
            if (area == HAND) {
                if (k == 0) {
                    flags |= 8;
                }
                flags |= 64;
            } else if (i != DUEL_INFO.localPlayer) {
                flags |= 32;
            }
            if (boardCard->location.battlePosition) {
                flags |= 16;
            }
            SET(handle, 3, other.x);
            SET(handle, 4, other.y);
            SET(handle, 5, other.z);
            flags |= 512;
            show = 1;
            if (!boardCard->location.faceUp) {
                int inspect;
                canSee = 0;
                inspect = 0;
                switch (k) {
                case 0:
                    if (CardText_IsVisible()) {
                        inspect = 1;
                    }
                    break;
                }
                if (inspect) {
                    if ((owner == DUEL_INFO.localPlayer && zone != DECK) ||
                            gOv002_Duel_DuelKind == 3) {
                        canSee = 1;
                    }
                }
                if (!canSee) {
                    show = 0;
                }
            }
            j = show ? boardCard->cardId : 0;
            if (previousFlags & 256) {
                item->cardId = self->pending[slot];
                previousFlags &= ~256;
                self->ids[slot] = self->pending[slot];
            } else if (j != self->ids[slot]) {
                sprintf(item->path, gOv002_CardPictureNameFormat, j);
                self->pending[slot] = j;
                flags |= 256;
            }
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->hideTicks > 0 ||
                    j == DUEL_EFFECT_BATTLE_DESTRUCTION) {
                self->visible[slot] = 0;
            } else if (j == DUEL_EFFECT_ACTIVATION || j == DUEL_EFFECT_REMOVAL ||
                    j == DUEL_EFFECT_DESTRUCTION || self->hideCardTicks > 0 ||
                            (j == DUEL_EFFECT_REVEAL &&
                    !self->revealed) || (j == DUEL_EFFECT_TURN_COUNTER && !monster) ||
                    (j == DUEL_EFFECT_SUMMON && self->created) || j == DUEL_EFFECT_FUSION ||
                    j == DUEL_EFFECT_EXODIA || j == DUEL_EFFECT_DESTINY_BOARD ||
                    j == DUEL_EFFECT_FINAL_COUNTDOWN || (u32)(j - DUEL_EFFECT_HAND_SHUFFLE) <= 1) {
                self->visible[slot] = 0;
            } else if (k == 0 && self->moveDelay > 0 && ((owner == self->from.player &&
                    self->from.area == zone) || (owner == self->to.player &&
                    zone == self->to.area)) && zone != HAND && !special) {
                self->visible[slot] = 0;
            } else if (j == DUEL_EFFECT_DECK_SHUFFLE && self->step == 2 && zone == DECK) {
                self->visible[slot] = 0;
            } else if (j == DUEL_EFFECT_MONSTER_SHUFFLE && self->hideMonsters &&
                    self->monsterPlayer == owner &&
                    (self->monsterMask & (1 << zone))) {
                self->visible[slot] = 0;
            } else if (CardText_IsVisible() && Ov002_IsDialogVisible(&gOv002_Dialog)) {
                self->visible[slot] = 0;
            } else {
                self->visible[slot] = 1;
            }
        } else {
            self->visible[slot] = 0;
        }
        if (self->visible[slot]) {
            alpha = 31;
        } else {
            item->path[0] = 0;
            item->cardId = -1;
            item->flags = 0;
            flags = 0;
            self->ids[slot] = -1;
            self->pending[slot] = -1;
            previousFlags = 0;
            alpha = 0;
        }
        SET(handle, 0, flags);
        SET(handle, 1, previousFlags);
        SET(handle, 11, alpha);
    }
    flags = Script_GetSharedValue(23);
    if (selected.player != self->cursor.player || selected.area != self->cursor.area ||
            selected.index != self->cursor.index) {
        flags = selected.area == HAND ? 8 : 0;
    } else if (flags > 0) {
        flags--;
    }
    Script_SetSharedValue(23, flags);
    self->cursor = selected;
    for (int owner = 0; owner < 2; owner++) {
        for (int i = 0; i <= 4; i++) {
            Ov002BoardCard *boardCard = Ov002_FetchBoardCardEntry(&board->entries, owner, i, 0);
            Ov002Picture *item;
            int flags, j, alpha;
            void *handle;
            slot = owner * 5 + i;
            item = &self->stats[slot];
            handle = SUBGET(self, 3, slot);
            flags = 0;
            Ov002_GetDuelEffectPosition(self, owner, i, 0, &tmp);
            if (boardCard->active && boardCard->location.faceUp) {
                flags |= 1;
                if (self->mode == DUEL_EFFECT_BATTLE_DAMAGE) {
                    statResult = -1;
                } else if (Script_GetSharedValue(1) & 2) {
                    statResult = -1;
                } else {
                    statResult = Ov002_MakeMiniMonsterPath(self, boardCard->cardId,
                            !boardCard->location.battlePosition,
                                    owner == (DUEL_INFO.localPlayer ^ 1),
                            item->path, owner, i);
                }
                if (statResult >= 0) {
                    if (strcmp((unsigned char *)item, (unsigned char *)self->names + slot * 32)) {
                        flags |= 256;
                        strcpy((char *)self->names + slot * 32, item->path);
                    }
                    flags |= 4096;
                    if (statResult & 256) {
                        flags |= (statResult & 255) == 0 ? 8192 : 16384;
                    }
                    if (boardCard->cardId == OBELISK_THE_TORMENTOR ||
                            boardCard->cardId == SLIFER_THE_SKY_DRAGON ||
                            boardCard->cardId == THE_WINGED_DRAGON_OF_RA ||
                                    (u32)(boardCard->cardId -
                            URIA_LORD_OF_SEARING_FLAMES) <= 2) {
                        flags |= 1 << 15;
                    }
                }
                if (!(item->flags & 512)) {
                    SET(handle, 3, tmp.x);
                    SET(handle, 4, tmp.y);
                    SET(handle, 5, tmp.z);
                    flags |= 512;
                    item->flags |= 512;
                }
            } else {
                item->path[0] = 0;
                item->cardId = -1;
                item->flags = 0;
                self->names[slot][0] = 0;
            }
            SET(handle, 0, flags);
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->hideTicks > 0 || (u32)(j -
                    DUEL_EFFECT_EXODIA) <= 2) {
                alpha = 0;
            } else if ((owner == self->current[0].player && i == self->current[0].area) ||
                    (owner == self->current[1].player && i == self->current[1].area)) {
                alpha = 0;
            } else if (Script_GetSharedValue(1) & 2) {
                alpha = 0;
            } else {
                if (((Script_GetSharedValue(1) & 1) || self->mode == DUEL_EFFECT_SUMMON ||
                        self->mode == DUEL_EFFECT_REMOVAL ||
                        self->mode == DUEL_EFFECT_DESTRUCTION || self->hideCardTicks > 0 ||
                        self->mode == DUEL_EFFECT_REVEAL) && owner == self->detail.player &&
                        i == self->detail.area) {
                    alpha = 0;
                } else if (self->moveDelay > 0 && ((owner == self->from.player &&
                        self->from.area == i) || (owner == self->to.player &&
                        i == self->to.area))) {
                    alpha = 0;
                } else if (((Script_GetSharedValue(1) & 1) || self->faceUpView) &&
                        self->fadeOtherStatsOnDetailSide &&
                        owner == self->detail.player && i != self->detail.area &&
                        self->detail.area <= LAST_MONSTER_SLOT) {
                    j = tmp.x - (camera.x >> 4);
                    if (j < 0) {
                        j = -j;
                    }
                    if (j <= 36) {
                        alpha = 31;
                    } else if (j >= 72) {
                        alpha = 0;
                    } else {
                        alpha = ((j - 36) * 31) / 36;
                    }
                } else {
                    alpha = tmp.z > (camera.z >> 4) - 40 ? 0 : 31;
                }
            }
            SET(handle, 11, alpha);
        }
    }
    {
        Detail *detail;
        int detailId;
        void *handle;
        int flags, previousFlags;
        handle = SUBGET(self, 3, 10);
        flags = 0;
        previousFlags = ScriptObject_GetValueThunk(handle, 1);
        j = self->mode;
        if ((j == DUEL_EFFECT_SUMMON && !self->showDetail) || j == DUEL_EFFECT_BATTLE_DESTRUCTION ||
                j == DUEL_EFFECT_REMOVAL || j == DUEL_EFFECT_DESTRUCTION ||
                        self->hideCardTicks > 0 ||
                (j == DUEL_EFFECT_REVEAL && !self->revealed) || j == DUEL_EFFECT_EXODIA ||
                j == DUEL_EFFECT_DESTINY_BOARD || j == DUEL_EFFECT_FINAL_COUNTDOWN ||
                (self->detail.player == self->current[0].player &&
                self->detail.area == self->current[0].area) ||
                (self->detail.player == self->current[1].player &&
                self->detail.area == self->current[1].area) || (self->moveDelay > 0 &&
                ((self->detail.player == self->from.player &&
                self->detail.area == self->from.area) || (self->detail.player == self->to.player &&
                self->detail.area == self->to.area))) || self->hideDetail) {
            self->shownId = -1;
            self->pendingId = -1;
            self->detailFlags = 0;
            self->detail = selected;
            SET(handle, 0, 0);
        } else if (face) {
            j = card->cardId;
            detail = (Detail *)Ov002_GetCardViewInfo(self, j, 1, selected.player, selected.area);
            detailId = detail->id;
            flags |= 1;
            j = Card_IsToon(detailId);
            if (j) {
                flags |= 8192;
            }
            if (card->location.battlePosition) {
                flags |= 16;
            }
            if (previousFlags & 2048) {
                self->detailFlags &= ~16;
                if (flags & 16) {
                    self->detailFlags |= 16;
                }
                previousFlags &= ~2048;
            } else if ((flags ^ self->detailFlags) & 16) {
                flags |= 2048;
            }
            if (previousFlags & 256) {
                previousFlags &= ~256;
                self->shownId = self->pendingId;
            } else if (detailId != self->shownId) {
                self->pendingId = detailId;
                flags |= 256;
            } else if (ready && self->shownId == self->pendingId &&
                    detail->kind != Script_GetSharedValue(21)) {
                self->pendingId = detailId;
                flags |= 256;
            }
            if (!self->cursorDelay) {
                SET(handle, 14, detail->kind);
                SET(handle, 15, detail->sub);
                SET(handle, 13, detail->frame);
                j = flags & 16;
                SET(handle, 3, pos.x + (j ? detail->tx : detail->x));
                SET(handle, 4, pos.y + (j ? detail->ty : detail->y));
                SET(handle, 5, pos.z + ((j ? detail->tz : detail->z) - 6));
                SET(handle, 10, detail->scale);
                self->detail = selected;
                flags |= 512;
            }
        } else {
            if (!self->cursorDelay) {
                self->shownId = -1;
                self->pendingId = -1;
                self->detailFlags = 0;
                self->detail = selected;
                self->detail.area = 31;
            }
            Script_SetSharedValue(1, Script_GetSharedValue(1) & ~1);
        }
        if (self->signalSummon) {
            self->signalSummon = 0;
            flags |= 1 << 14;
        }
        if (self->signalMaterial) {
            self->signalMaterial = 0;
            flags |= 1 << 15;
        }
        if (!self->cursorDelay) {
            SET(handle, 0, flags);
            SET(handle, 1, previousFlags);
        }
    }
    {
        void *handle;
        int flags;
        handle = SUBGET(self, 3, 11);
        flags = 0;
        if (self->showPopup) {
            Popup *popup = Ov002_GetSummonView((int)self, self->popupId, 0, -1, -1);
            flags |= 1;
            SET(handle, 14, popup->kind);
            SET(handle, 13, popup->frame);
            SET(handle, 3, pos.x + popup->x);
            SET(handle, 4, pos.y + popup->y);
            SET(handle, 5, pos.z + popup->z);
            SET(handle, 6, popup->rx);
            SET(handle, 7, popup->ry);
            SET(handle, 8, popup->rz);
            SET(handle, 10, popup->scale);
            SET(handle, 12, popup->angle);
        }
        SET(handle, 0, flags);
        if (self->showPopup) {
            self->showPopup = 0;
        }
    }
    Script_SetSharedValue(2, self->mode);
    Script_SetSharedValue(3, self->step);
    /* The script receives pile counts capped at forty. */
    Player *counts = (Player *)board->entries.piles;
    for (int i = 0; i < 2; counts++, i++) {
        j = counts->piles[1].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == DUEL_INFO.localPlayer ? 10 : 11, j);
        j = counts->piles[0].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == DUEL_INFO.localPlayer ? 12 : 13, j);
        j = counts->piles[2].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == DUEL_INFO.localPlayer ? 14 : 15, j);
        j = counts->piles[3].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == DUEL_INFO.localPlayer ? 16 : 17, j);
    }
    self->tick++;
}
