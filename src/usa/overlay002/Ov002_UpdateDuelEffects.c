#include "../game/ov002_board.h"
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
/* The Ov002EffectPoint of game/ov002_animation.h, which clashes with this file's own views. */
typedef struct Ov002EffectPoint { int x, y, z; } Vec;
typedef struct Obj Obj;
typedef struct { Ov002PileView piles[4]; } Player;
typedef struct {
    Ov002BoardEntries entries;
    char pad578[24];
    Ov002BoardLocation selection;
} Board;
typedef struct { int pad[4]; int tick; } Context;
typedef struct { char name[32]; int id, flags; } Picture;
typedef struct DuelEffects {
    Script *main, *sub;
    int unk8, unkC, tick;
    Picture entries[46], stats[10], pair[2], effects[6], preview[3], two[2];
    char names[10][32];
    int ids[3], pending[3];
    int shownId, pendingId, detailFlags, unkC40, unkC44, unkC48;
    int fieldSoundCard, soundDelay, mode, argument, unkC5C, step, timer;
    Ov002BoardLocation selected, from, to, previous, detail, cursor, current[2], last[2];
    char pad7c[76];
    int unkCC8;
    int unkCCC, unkCD0, moveDelay, cursorDelay, unkCDC, shufflePlayer;
    int unkCE4, unkCE8, unkCEC, unkCF0, unkCF4, unkCF8, unkCFC;
    int visible[3], counterKind, unkD10, popupId, unkD18, showPopup;
    int unkD20;
    int unkD24, unkD28, unkD2C, created, unkD34, unkD38, unkD3C, unkD40, unkD44, unkD48, unkD4C;
    Script *tasks[2];
} DuelEffects;
typedef struct CardView CardView;
typedef Vec triple_02023d44_t;
typedef struct { char p[0x68]; Vec a, b, c; } src_02023d44_t;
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
extern char gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[], data_ov002_022ccf0c[];
extern struct {int mode, player;} gOv002_DuelInfo;
extern int gOv002_Duel_DuelKind;
extern struct { char pad[0xd8]; int music; } gOv002_DuelScene;
extern Ov002Dialog gOv002_Dialog;
extern Board gOv002_BoardView;
extern Ov002SpriteEffect gOv002_SpriteEffects[];
extern int Script_GetCameraVectors(src_02023d44_t *src, triple_02023d44_t *, triple_02023d44_t *,
        triple_02023d44_t *);
struct ScriptModel;
extern int Script_IsModelReady(struct ScriptModel *model);
extern int CardText_IsVisible(void);
extern int Card_IsToon(int id);
extern int Sound_FadeOut(unsigned int id, int frames);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern Ov002BoardCard *Ov002_ScrollToHandCardEntry(Ov002HandView *hand, int index);
extern int func_ov002_022a1674(Ov002Dialog *dialog);
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern int Ov002_IsCursorOnOpponentCard(struct Obj *self);
extern int Ov002_GetBoardCursorAlpha(char *self);
struct Ov002Animation;
extern int Ov002_GetDuelEffectPosition(struct Ov002Animation *effects, int player, int area,
        int index, struct Ov002EffectPoint *out);
/* DuelEffects above is this file's view of the Ov002Animation. */
#define ANIMATION_OF(effects) ((struct Ov002Animation *)(effects))
extern int Ov002_MakeMiniMonsterPath(Context *effects, int id, int attackPosition, int opposing,
        char *out, int player, int slotOrForced);
extern CardView *Ov002_GetCardViewInfo(void *unused, int id, int allowFallback, int player,
        int slot);
extern void *Ov002_GetSummonView(int unused, int cardId, int allowFallback, int player, int slot);
extern int Ov002_GetFieldSpellSound(int cardId);
#define GET(p,k,i) Script_FindObject((p)->main,k,i)
#define SUBGET(p,k,i) Script_FindObject((p)->sub,k,i)
#define SET(h,k,v) ScriptObject_SetValue(h,k,v)
extern int Ov002_UpdateSummonEffect(DuelEffects *effects);
extern int Ov002_UpdateBattleDamageEffect(char *self);
extern int Ov002_UpdateBattleDestructionEffect(char *self);
extern int Ov002_UpdatePlacementEffect(char *self);
extern int Ov002_UpdateActivationEffect(char *self);
extern int Ov002_UpdateSlotLinkEffect(char *self);
extern int Ov002_UpdateMaterialEffect(char *self);
extern int Ov002_UpdateNegationEffect(char *self);
extern int Ov002_UpdateRemovalEffect(char *self);
extern int Ov002_UpdateDestructionEffect(char *self);
extern int Ov002_UpdateRevealEffect(char *self);
extern int Ov002_UpdateCardMoveEffect(char *self);
extern int Ov002_UpdateCounterEffect(char *self);
extern int Ov002_UpdateTurnCounterEffect(char *self);
extern int Ov002_UpdateFieldSpellEffect(char *self);
extern int Ov002_UpdateFusionEffect(char *self);
extern int Ov002_UpdateExodiaEffect(char *self);
extern int Ov002_UpdateDestinyBoardEffect(char *self);
extern int Ov002_UpdateFinalCountdownEffect(char *self);
extern int Ov002_UpdateDeckShuffleEffect(char *self);
extern int Ov002_UpdateHandShuffleEffect(char *self);
extern int Ov002_UpdateMonsterShuffleEffect(char *self);
extern int Ov002_UpdateDieRollEffect(char *self);
extern int Ov002_UpdateCoinTossEffect(char *self);
extern int Ov002_UpdateHandshakeEffect(char *self);
extern int Ov002_UpdateDuelStartDelay(char *self);
extern int Ov002_UpdateDuelResultEffect(char *self);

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
void Ov002_UpdateDuelEffects(DuelEffects *self) {
    Board *board = &gOv002_BoardView;
    Vec pos, camera, tmp, other;
    Ov002BoardLocation selected, adjacent, packed;
    Ov002BoardCard *card;
    int ready;
    src_02023d44_t *scene;
    long slot; /* Using int changes the stack layout. */
    int statResult;
    Ov002HandView *handList;
    int show, canSee;
    int previousMode;
    int category;
    int owner;
    int i;
    Picture *item;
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
        selected = board->selection;
        break;
    }
    index = selected.index;
    selectedArea = selected.area;
    player = selected.player;
    Ov002_GetDuelEffectPosition(ANIMATION_OF(self), player, selectedArea, index, &pos);
    card = Ov002_FetchBoardCardEntry((char *)board, player, selectedArea, index);
    id = card ? card->cardId : 0;
    localHand = selected.player == gOv002_DuelInfo.player && selected.area == HAND ? 1 : 0;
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
        Ov002_UpdateBattleDamageEffect((char *)self);
        break;
    case DUEL_EFFECT_BATTLE_DESTRUCTION:
        Ov002_UpdateBattleDestructionEffect((char *)self);
        break;
    case DUEL_EFFECT_PLACEMENT:
        Ov002_UpdatePlacementEffect((char *)self);
        break;
    case DUEL_EFFECT_ACTIVATION:
        Ov002_UpdateActivationEffect((char *)self);
        break;
    case DUEL_EFFECT_SLOT_LINK:
        Ov002_UpdateSlotLinkEffect((char *)self);
        break;
    case DUEL_EFFECT_MATERIAL:
        Ov002_UpdateMaterialEffect((char *)self);
        break;
    case DUEL_EFFECT_NEGATION:
        Ov002_UpdateNegationEffect((char *)self);
        break;
    case DUEL_EFFECT_REMOVAL:
        Ov002_UpdateRemovalEffect((char *)self);
        break;
    case DUEL_EFFECT_DESTRUCTION:
        Ov002_UpdateDestructionEffect((char *)self);
        break;
    case DUEL_EFFECT_REVEAL:
        Ov002_UpdateRevealEffect((char *)self);
        break;
    case DUEL_EFFECT_CARD_MOVE:
        Ov002_UpdateCardMoveEffect((char *)self);
        break;
    case DUEL_EFFECT_COUNTER:
        Ov002_UpdateCounterEffect((char *)self);
        break;
    case DUEL_EFFECT_TURN_COUNTER:
        Ov002_UpdateTurnCounterEffect((char *)self);
        break;
    case DUEL_EFFECT_FIELD_SPELL:
        Ov002_UpdateFieldSpellEffect((char *)self);
        break;
    case DUEL_EFFECT_FUSION:
        Ov002_UpdateFusionEffect((char *)self);
        break;
    case DUEL_EFFECT_EXODIA:
        Ov002_UpdateExodiaEffect((char *)self);
        break;
    case DUEL_EFFECT_DESTINY_BOARD:
        Ov002_UpdateDestinyBoardEffect((char *)self);
        break;
    case DUEL_EFFECT_FINAL_COUNTDOWN:
        Ov002_UpdateFinalCountdownEffect((char *)self);
        break;
    case DUEL_EFFECT_DECK_SHUFFLE:
        Ov002_UpdateDeckShuffleEffect((char *)self);
        break;
    case DUEL_EFFECT_HAND_SHUFFLE:
        Ov002_UpdateHandShuffleEffect((char *)self);
        break;
    case DUEL_EFFECT_MONSTER_SHUFFLE:
        Ov002_UpdateMonsterShuffleEffect((char *)self);
        break;
    case DUEL_EFFECT_DIE_ROLL:
        Ov002_UpdateDieRollEffect((char *)self);
        break;
    case DUEL_EFFECT_COIN_TOSS:
        Ov002_UpdateCoinTossEffect((char *)self);
        break;
    case DUEL_EFFECT_HANDSHAKE:
        Ov002_UpdateHandshakeEffect((char *)self);
        break;
    case DUEL_EFFECT_START_DELAY:
        Ov002_UpdateDuelStartDelay((char *)self);
        break;
    case DUEL_EFFECT_RESULT:
        Ov002_UpdateDuelResultEffect((char *)self);
        break;
    }
    if (self->unkD44 && !self->unkCCC) {
        int i, j;
        void *handle;
        int alpha;
        for (i = 0; i < 2; i++) {
            Ov002BoardLocation *current = &self->current[i];
            Ov002BoardLocation *last = &self->last[i];
            int offset = i * 40;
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
                    self->unkD44 = 0;
                } else if (!self->tasks[i]) {
                    for (j = 0; j < 10; j++) {
                        int a = j / 5, b = j % 5;
                        Ov002BoardCard *c;
                        if (i == 1 && a == self->current[0].player && self->current[0].area == b) {
                            continue;
                        }
                        if (a == self->last[0].player && self->last[0].area == b) {
                            continue;
                        }
                        if (a == self->last[1].player && self->last[1].area == b) {
                            continue;
                        }
                        c = Ov002_FetchBoardCardEntry((char *)board, a, b, 256);
                        if (!c || !c->active) {
                            continue;
                        }
                        Ov002_GetDuelEffectPosition(ANIMATION_OF(self), a, b, 0, &tmp);
                        self->tasks[i] = (Script *)Ov002_StartSpriteEffect(gOv002_SpriteEffects, 50, i,
                                &tmp.x, 0);
                        packed.player = (u16)a;
                        packed.area = (u16)b;
                        packed.index = 0;
                        packed.faceUp = 0;
                        packed.battlePosition = 0;
                        self->current[i] = packed;
                        /* self->effects[i+3].name; the member form does not match. */
                        sprintf((char *)self->effects + (offset + 120), gOv002_CardPictureNameFormat,
                                c->cardId);
                        sprintf(self->effects[2].name, gOv002_SharedCardEffectPath);
                        self->unkD44 = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!self->unkD44) {
        int found = 0, i, j;
        for (i = 0; i < 2; i++) {
            for (j = 0; j <= 4; j++) {
                Ov002BoardCard *c = Ov002_FetchBoardCardEntry((char *)board, i, j, 256);
                if (c && c->active) {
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
    if (self->unkCC8 > 0) {
        self->unkCC8--;
    }
    if (self->unkCCC > 0) {
        self->unkCCC--;
    }
    if (self->unkCD0 > 0) {
        self->unkCD0--;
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
        self->unkC44 = 0;
        self->unkCF4 = 0;
        mode = self->mode;
        if (mode == DUEL_EFFECT_SUMMON && self->unkD18) {
            x = pos.x;
            y = pos.y;
            z = pos.z;
            y2 = y;
            z2 = z;
        } else if (mode == DUEL_EFFECT_NONE && !self->unkCC8 && !self->unkCCC && self->unkD3C) {
            x = 0;
            y = 0;
            z = -32;
            y2 = 192;
            z2 = 192;
            self->unkCF4 = 1;
        } else if ((mode == DUEL_EFFECT_ACTIVATION || mode == DUEL_EFFECT_TURN_COUNTER) &&
                self->unkCF0) {
            x = 0;
            y = 0;
            z = 32;
            y2 = 192;
            z2 = 288;
            self->unkCF4 = 1;
        } else if (mode == DUEL_EFFECT_BATTLE_DAMAGE || mode == DUEL_EFFECT_BATTLE_DESTRUCTION ||
                mode == DUEL_EFFECT_ACTIVATION || mode == DUEL_EFFECT_SLOT_LINK ||
                mode == DUEL_EFFECT_DESTRUCTION || mode == DUEL_EFFECT_REVEAL ||
                (mode == DUEL_EFFECT_COUNTER && !self->counterKind) ||
                mode == DUEL_EFFECT_TURN_COUNTER || (mode == DUEL_EFFECT_SUMMON && self->unkD2C) ||
                self->unkCF8 || (self->unkD3C && mode != DUEL_EFFECT_DECK_SHUFFLE)) {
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
        } else if (face && !(mode == DUEL_EFFECT_SUMMON && !self->unkD24) &&
                mode != DUEL_EFFECT_MONSTER_SHUFFLE) {
            if (self->unkC40 >= 30) {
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
            self->unkC44 = 1;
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
        if (self->unkCF4) {
            flags |= 2;
        } else {
            flags &= ~2;
        }
        Script_SetSharedValue(0, flags);
    }
    if (self->unkC44 && (id == OBELISK_THE_TORMENTOR || id == SLIFER_THE_SKY_DRAGON ||
            id == THE_WINGED_DRAGON_OF_RA || (u32)(id - URIA_LORD_OF_SEARING_FLAMES) <= 2)) {
        self->unkC40++;
    } else {
        self->unkC40 = 0;
    }
    int blend, target;
    target = Ov002_IsCursorOnOpponentCard((struct Obj *)&gOv002_BoardView);
    blend = Ov002_GetBoardCursorAlpha((char *)board);
    for (int n = 0; n < 2; n++) {
        int scaled = (blend * 24) >> 8;
        void *handle;
        int flags, alpha;
        handle = GET(self, 3, n + 49);
        flags = 0;
        flags |= 3;
        if (selected.area == HAND) {
            flags |= 64;
            if (!CardText_IsVisible() || !func_ov002_022a1674(&gOv002_Dialog)) {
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
        if (anyEffect() || self->mode != DUEL_EFFECT_NONE || self->unkD3C != 0) {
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
            Ov002BoardCard *c;
            int start;
            int j, alpha;
            start = list->first;
            c = (Ov002BoardCard *)Ov002_ScrollToHandCardEntry(list, n + start);
            slot = owner * 8 + n;
            item = &self->entries[slot];
            handle = GET(self, 3, slot);
            flags = 0;
            previousFlags = ScriptObject_GetValueThunk(handle, 1);
            flags |= 1;
            j = c->location.faceUp ? c->cardId : 0;
            if (previousFlags & 256) {
                item->id = j;
                previousFlags &= ~256;
            } else if (j != item->id) {
                sprintf(item->name, data_ov002_022ccf0c, j);
                flags |= 256;
            }
            Ov002_GetDuelEffectPosition(ANIMATION_OF(self), owner, HAND, n + start, &tmp);
            if (self->mode == DUEL_EFFECT_HAND_SHUFFLE && self->shufflePlayer == owner) {
                int y = tmp.y + (-64 * self->unkCDC) / 256;
                int sign = owner == gOv002_DuelInfo.player ? 1 : -1;
                tmp.y = y;
                tmp.z += (40 * sign * self->unkCDC) / 256;
            }
            SET(handle, 3, tmp.x);
            SET(handle, 4, tmp.y);
            SET(handle, 5, tmp.z);
            SET(handle, 0, flags | 512);
            SET(handle, 1, previousFlags);
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->unkCCC > 0 ||
                    j == DUEL_EFFECT_FIELD_SPELL) {
                alpha = 0;
            } else if (owner == gOv002_DuelInfo.player) {
                alpha = camera.z >> 4;
                if (j == DUEL_EFFECT_SUMMON || (j == DUEL_EFFECT_ACTIVATION && !self->unkCF0) ||
                        j == DUEL_EFFECT_SLOT_LINK || j == DUEL_EFFECT_REMOVAL ||
                        j == DUEL_EFFECT_DESTRUCTION || self->unkCD0 > 0 ||
                                j == DUEL_EFFECT_REVEAL ||
                        (j == DUEL_EFFECT_TURN_COUNTER && !self->unkCF0) || (u32)(j -
                        DUEL_EFFECT_FUSION) <= 3) {
                    alpha = 0;
                } else if (alpha >= 272) {
                    alpha = 31;
                } else if (alpha <= 240) {
                    alpha = 0;
                } else {
                    alpha = ((alpha - 240) * 31) / 32;
                }
            } else if (owner != gOv002_DuelInfo.player && hand && !localHand && (u32)(j -
                    DUEL_EFFECT_REMOVAL) <= 1) {
                alpha = 0;
            } else {
                alpha = 31;
            }
            SET(handle, 11, alpha);
        }
        for (; n < 8; n++) {
            Picture *item;
            void *handle;
            slot = owner * 8 + n;
            item = &self->entries[slot];
            item->name[0] = 0;
            item->id = -1;
            item->flags = 0;
            handle = GET(self, 3, slot);
            SET(handle, 0, 0);
            SET(handle, 1, 0);
        }
        for (i = 0; i < 16; i++) {
            Ov002BoardCard *c;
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
            c = Ov002_FetchBoardCardEntry((char *)board, owner, category, 0);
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
            if (c->active) {
                flags |= 1;
                if (c->location.battlePosition) {
                    flags |= 16;
                }
                j = c->location.faceUp ? c->cardId : 0;
                if (previousFlags & 256) {
                    item->id = j;
                    previousFlags &= ~256;
                } else if (j != item->id) {
                    sprintf(item->name, data_ov002_022ccf0c, j);
                    flags |= 256;
                }
                if (!(item->flags & 512) || (u32)(i - 12) <= 3) {
                    Ov002_GetDuelEffectPosition(ANIMATION_OF(self), owner, i, 0, &tmp);
                    SET(handle, 3, tmp.x);
                    SET(handle, 4, tmp.y);
                    SET(handle, 5, tmp.z);
                    flags |= 512;
                    item->flags |= 512;
                }
            } else {
                item->name[0] = 0;
                item->id = -1;
                item->flags = 0;
            }
            SET(handle, 0, flags);
            SET(handle, 1, previousFlags);
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->unkCCC > 0) {
                alpha = 0;
            } else if ((j == DUEL_EFFECT_ACTIVATION || j == DUEL_EFFECT_REMOVAL ||
                    j == DUEL_EFFECT_DESTRUCTION || self->unkCD0 > 0 || (j == DUEL_EFFECT_REVEAL &&
                    !self->unkD38) || (j == DUEL_EFFECT_TURN_COUNTER && !monster) ||
                    (j == DUEL_EFFECT_SUMMON && self->created)) && selected.player == owner &&
                    selected.area == category && !special) {
                alpha = 0;
            } else if (self->moveDelay > 0 && ((owner == self->from.player &&
                    self->from.area == category) || (owner == self->to.player &&
                    category == self->to.area)) && !special) {
                alpha = 0;
            } else if (j == DUEL_EFFECT_DECK_SHUFFLE && self->step == 2 && category == DECK) {
                alpha = 0;
            } else if (j == DUEL_EFFECT_MONSTER_SHUFFLE && self->unkCEC && self->unkCE8 == owner &&
                    (self->unkCE4 & (1 << category))) {
                alpha = 0;
            } else {
                alpha = 31;
            }
            SET(handle, 11, alpha);
        }
    }
    int zone;
    Ov002BoardCard *c;
    int area, k;
    for (k = 0; k < 3; k++) {
        int j, count, slot;
        void *handle;
        int flags, special, monster, alpha;
        int start;
        c = 0;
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
            c = card;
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
                    c = Ov002_FetchBoardCardEntry((char *)board, i, area, index);
                    Ov002_GetDuelEffectPosition(ANIMATION_OF(self), i, area, index, &other);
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
                c = Ov002_FetchBoardCardEntry((char *)board, i, area, index);
                Ov002_GetDuelEffectPosition(ANIMATION_OF(self), i, area, index, &other);
            }
        }
        if (c && c->active) {
            special = (u32)(zone - EXTRA_DECK) <= 3 ? 1 : 0;
            monster = zone >= 0 && zone <= 4 ? 1 : 0;
            flags |= 5;
            if (area == HAND) {
                if (k == 0) {
                    flags |= 8;
                }
                flags |= 64;
            } else if (i != gOv002_DuelInfo.player) {
                flags |= 32;
            }
            if (c->location.battlePosition) {
                flags |= 16;
            }
            SET(handle, 3, other.x);
            SET(handle, 4, other.y);
            SET(handle, 5, other.z);
            flags |= 512;
            show = 1;
            if (!c->location.faceUp) {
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
                    if ((owner == gOv002_DuelInfo.player && zone != DECK) ||
                            gOv002_Duel_DuelKind == 3) {
                        canSee = 1;
                    }
                }
                if (!canSee) {
                    show = 0;
                }
            }
            j = show ? c->cardId : 0;
            if (previousFlags & 256) {
                item->id = self->pending[slot];
                previousFlags &= ~256;
                self->ids[slot] = self->pending[slot];
            } else if (j != self->ids[slot]) {
                sprintf(item->name, gOv002_CardPictureNameFormat, j);
                self->pending[slot] = j;
                flags |= 256;
            }
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->unkCCC > 0 ||
                    j == DUEL_EFFECT_BATTLE_DESTRUCTION) {
                self->visible[slot] = 0;
            } else if (j == DUEL_EFFECT_ACTIVATION || j == DUEL_EFFECT_REMOVAL ||
                    j == DUEL_EFFECT_DESTRUCTION || self->unkCD0 > 0 || (j == DUEL_EFFECT_REVEAL &&
                    !self->unkD38) || (j == DUEL_EFFECT_TURN_COUNTER && !monster) ||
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
            } else if (j == DUEL_EFFECT_MONSTER_SHUFFLE && self->unkCEC && self->unkCE8 == owner &&
                    (self->unkCE4 & (1 << zone))) {
                self->visible[slot] = 0;
            } else if (CardText_IsVisible() && func_ov002_022a1674(&gOv002_Dialog)) {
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
            item->name[0] = 0;
            item->id = -1;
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
            Ov002BoardCard *c = Ov002_FetchBoardCardEntry((char *)board, owner, i, 0);
            Picture *item;
            int flags, j, alpha;
            void *handle;
            slot = owner * 5 + i;
            item = &self->stats[slot];
            handle = SUBGET(self, 3, slot);
            flags = 0;
            Ov002_GetDuelEffectPosition(ANIMATION_OF(self), owner, i, 0, &tmp);
            if (c->active && c->location.faceUp) {
                flags |= 1;
                if (self->mode == DUEL_EFFECT_BATTLE_DAMAGE) {
                    statResult = -1;
                } else if (Script_GetSharedValue(1) & 2) {
                    statResult = -1;
                } else {
                    statResult = Ov002_MakeMiniMonsterPath((Context *)self, c->cardId,
                            !c->location.battlePosition, owner == (gOv002_DuelInfo.player ^ 1),
                            item->name, owner, i);
                }
                if (statResult >= 0) {
                    if (strcmp((unsigned char *)item, (unsigned char *)self->names + slot * 32)) {
                        flags |= 256;
                        strcpy((char *)self->names + slot * 32, item->name);
                    }
                    flags |= 4096;
                    if (statResult & 256) {
                        flags |= (statResult & 255) == 0 ? 8192 : 16384;
                    }
                    if (c->cardId == OBELISK_THE_TORMENTOR || c->cardId == SLIFER_THE_SKY_DRAGON ||
                            c->cardId == THE_WINGED_DRAGON_OF_RA || (u32)(c->cardId -
                            URIA_LORD_OF_SEARING_FLAMES) <= 2) {
                        flags |= 32768;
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
                item->name[0] = 0;
                item->id = -1;
                item->flags = 0;
                self->names[slot][0] = 0;
            }
            SET(handle, 0, flags);
            j = self->mode;
            if (j == DUEL_EFFECT_BATTLE_DAMAGE || self->unkCCC > 0 || (u32)(j -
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
                        self->mode == DUEL_EFFECT_DESTRUCTION || self->unkCD0 > 0 ||
                        self->mode == DUEL_EFFECT_REVEAL) && owner == self->detail.player &&
                        i == self->detail.area) {
                    alpha = 0;
                } else if (self->moveDelay > 0 && ((owner == self->from.player &&
                        self->from.area == i) || (owner == self->to.player &&
                        i == self->to.area))) {
                    alpha = 0;
                } else if (((Script_GetSharedValue(1) & 1) || self->unkC44) && self->unkC48 &&
                        owner == self->detail.player && i != self->detail.area &&
                        self->detail.area <= 4) {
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
        int v;
        void *handle;
        int flags, previousFlags;
        handle = SUBGET(self, 3, 10);
        flags = 0;
        previousFlags = ScriptObject_GetValueThunk(handle, 1);
        j = self->mode;
        if ((j == DUEL_EFFECT_SUMMON && !self->unkD24) || j == DUEL_EFFECT_BATTLE_DESTRUCTION ||
                j == DUEL_EFFECT_REMOVAL || j == DUEL_EFFECT_DESTRUCTION || self->unkCD0 > 0 ||
                (j == DUEL_EFFECT_REVEAL && !self->unkD38) || j == DUEL_EFFECT_EXODIA ||
                j == DUEL_EFFECT_DESTINY_BOARD || j == DUEL_EFFECT_FINAL_COUNTDOWN ||
                (self->detail.player == self->current[0].player &&
                self->detail.area == self->current[0].area) ||
                (self->detail.player == self->current[1].player &&
                self->detail.area == self->current[1].area) || (self->moveDelay > 0 &&
                ((self->detail.player == self->from.player &&
                self->detail.area == self->from.area) || (self->detail.player == self->to.player &&
                self->detail.area == self->to.area))) || self->unkCF4) {
            self->shownId = -1;
            self->pendingId = -1;
            self->detailFlags = 0;
            self->detail = selected;
            SET(handle, 0, 0);
        } else if (face) {
            j = card->cardId;
            detail = (Detail *)Ov002_GetCardViewInfo(self, j, 1, selected.player, selected.area);
            v = detail->id;
            flags |= 1;
            j = Card_IsToon(v);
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
            } else if (v != self->shownId) {
                self->pendingId = v;
                flags |= 256;
            } else if (ready && self->shownId == self->pendingId &&
                    detail->kind != Script_GetSharedValue(21)) {
                self->pendingId = v;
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
        if (self->unkD28) {
            self->unkD28 = 0;
            flags |= 16384;
        }
        if (self->unkD34) {
            self->unkD34 = 0;
            flags |= 32768;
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
        Script_SetSharedValue(i == gOv002_DuelInfo.player ? 10 : 11, j);
        j = counts->piles[0].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == gOv002_DuelInfo.player ? 12 : 13, j);
        j = counts->piles[2].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == gOv002_DuelInfo.player ? 14 : 15, j);
        j = counts->piles[3].count;
        if (j > 40) {
            j = 40;
        }
        Script_SetSharedValue(i == gOv002_DuelInfo.player ? 16 : 17, j);
    }
    self->tick++;
}
