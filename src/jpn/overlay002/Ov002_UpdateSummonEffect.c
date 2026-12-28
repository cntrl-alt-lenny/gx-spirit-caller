#include "../game/ov002_view.h"
#include "../game/ov002_animation.h"
#include "game/ov002_display_cards.h"
#include "../game/ov002_turn.h"
#include "../game/script_player.h"
#include <runtime/stdio.h>

/* What Ov002_GetSummonView returns, as far as it is used here. */
typedef struct { char pad[0x14]; short values[6]; } SummonView;
#include "../game/card_monster.h"

/* Ov002Animation.argument */
enum { SUMMON_NORMAL, SUMMON_SPECIAL_FACE_UP, SUMMON_SPECIAL_FACE_DOWN };

/* Sprite effects for the kinds of summon */
enum {
    SPRITE_TOON = 0x10,
    SPRITE_GOD_OR_SACRED_BEAST = 0x1d,
    SPRITE_SPECIAL_FACE_UP = 0x3b,
    SPRITE_NORMAL = 0x3e,
    SPRITE_SPECIAL_FACE_DOWN = 0x41
};

extern Ov002BoardView gOv002_BoardView;
extern char gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[];
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern void *Ov002_GetSummonView(int unused, int cardId, int allowFallback, int player, int slot);
extern CardMonster *Ov002_GetCardViewInfo(void *unused, int id, int allowFallback, int player,
        int slot);
extern int Card_IsToon(int id);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);

/* The IDs of the three Egyptian Gods follow each other, and so do those of the Sacred Beasts. */
static inline int isGodOrSacredBeast(int id) {
    int yes = 1;

    if ((unsigned)(id - OBELISK_THE_TORMENTOR) > 2 &&
            (unsigned)(id - URIA_LORD_OF_SEARING_FLAMES) > 2) {
        yes = 0;
    }
    return yes;
}

static inline int isFaceDownEffectRunning(Ov002SpriteEffect *sprite) {
    int i;

    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, sprite++) {
        if (sprite->script && sprite->effectId == SPRITE_SPECIAL_FACE_DOWN) {
            return 1;
        }
    }
    return 0;
}

/* Runs the picture and sounds of a summon. A card with a summon view shows it in step 3, others go
 * through step 4, and a face-down one through step 5. Returns 0 when it is over. */
int Ov002_UpdateSummonEffect(Ov002Animation *effects) {
    switch (effects->step) {
    case 0: {
        Ov002BoardLocation location = effects->selected;
        int area = location.area;
        int player = location.player;
        Ov002BoardCard *card = Ov002_FetchBoardCardEntry(&gOv002_BoardView.entries, player, area,
                location.index);
        gOv002_DuelStatus.visible = 0;
        effects->popupId = card->active ? card->cardId : KURIBOH;
        effects->popupActive = 0;
        effects->showPopup = 0;
        effects->hasPopup = Ov002_GetSummonView((int)effects, effects->popupId, 0, player, area) ?
                1 : 0;
        effects->showDetail = 0;
        effects->signalSummon = 0;
        effects->focusSummon = 0;
        effects->created = effects->argument == SUMMON_SPECIAL_FACE_DOWN ? 1 : 0;
        effects->step = 1;
        effects->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *sprite = gOv002_SpriteEffects;
        int enabled, effectId;
        if (effects->timer < 15) {
            break;
        }
        if (effects->argument == SUMMON_SPECIAL_FACE_DOWN) {
            enabled = effects->selected.player != DUEL_INFO.localPlayer ? 1 : 0;
        } else if (Card_IsToon(effects->popupId)) {
            enabled = effects->hasPopup ? 1 : 0;
        } else {
            enabled = 0;
        }
        if (effects->argument == SUMMON_SPECIAL_FACE_DOWN) {
            effectId = SPRITE_SPECIAL_FACE_DOWN;
        } else if (isGodOrSacredBeast(effects->popupId)) {
            effectId = SPRITE_GOD_OR_SACRED_BEAST;
        } else if (Card_IsToon(effects->popupId)) {
            effectId = SPRITE_TOON;
        } else if (effects->argument == SUMMON_SPECIAL_FACE_UP) {
            effectId = SPRITE_SPECIAL_FACE_UP;
        } else {
            effectId = SPRITE_NORMAL;
        }
        Ov002_StartSpriteEffect(sprite, effectId, enabled, &effects->position, 0);
        if (effects->argument == SUMMON_SPECIAL_FACE_DOWN) {
            sprintf(effects->effects[0].path, gOv002_CardPictureNameFormat, effects->popupId);
            sprintf(effects->effects[1].path, gOv002_SharedCardEffectPath);
            effects->step = 5;
            effects->timer = 0;
        } else {
            effects->step = 2;
            effects->timer = 0;
        }
        break;
    }
    case 2: {
        int delay;
        SummonView *view;
        if (isGodOrSacredBeast(effects->popupId)) {
            delay = 0x48;
        } else if (Card_IsToon(effects->popupId)) {
            delay = 0x18;
        } else if (effects->argument == SUMMON_SPECIAL_FACE_UP) {
            delay = 0x12;
        } else {
            delay = 0x18;
        }
        if (effects->timer == 30 && effects->hasPopup) {
            if (effects->popupId == OBELISK_THE_TORMENTOR ||
                    effects->popupId == SLIFER_THE_SKY_DRAGON ||
                    effects->popupId == THE_WINGED_DRAGON_OF_RA || (unsigned)(effects->popupId -
                    URIA_LORD_OF_SEARING_FLAMES) <= 2) {
                Sound_PlayEffect(0x4f, -1, 0, 1);
            }
        }
        if (effects->timer == delay - 16) {
            if (effects->hasPopup && effects->popupId != OBELISK_THE_TORMENTOR &&
                    effects->popupId != SLIFER_THE_SKY_DRAGON &&
                    effects->popupId != THE_WINGED_DRAGON_OF_RA &&
                    effects->popupId != URIA_LORD_OF_SEARING_FLAMES &&
                    effects->popupId != HAMON_LORD_OF_STRIKING_THUNDER &&
                    effects->popupId != RAVIEL_LORD_OF_PHANTASMS) {
                Sound_SetVolume(gOv002_DuelScene.music, 0, 15);
            }
        }
        if (effects->timer < delay) {
            break;
        }
        view = Ov002_GetSummonView((int)effects, effects->popupId, 0,
                effects->selected.player, effects->selected.area);
        if (!view) {
            /* The answer is not used. */
            Ov002_GetCardViewInfo(effects, effects->popupId, 1, effects->selected.player,
                    effects->selected.area);
        }
        if (view) {
            void *obj = Script_FindObject(effects->main, 1, 0);
            int effectId;
            ScriptObject_SetValue(obj, 6, view->values[0]);
            ScriptObject_SetValue(obj, 7, view->values[1]);
            ScriptObject_SetValue(obj, 8, view->values[2]);
            ScriptObject_SetValue(obj, 9, view->values[3]);
            ScriptObject_SetValue(obj, 10, view->values[4]);
            ScriptObject_SetValue(obj, 11, view->values[5]);
            if (effects->popupId != OBELISK_THE_TORMENTOR &&
                    effects->popupId != SLIFER_THE_SKY_DRAGON &&
                    effects->popupId != THE_WINGED_DRAGON_OF_RA &&
                    effects->popupId != URIA_LORD_OF_SEARING_FLAMES &&
                    effects->popupId != HAMON_LORD_OF_STRIKING_THUNDER &&
                    effects->popupId != RAVIEL_LORD_OF_PHANTASMS) {
                Sound_PlayEffect(0x28, -1, 0, 1);
            }
            effectId = -1;
            switch (effects->popupId) {
            case DARK_MAGICIAN_GIRL:
                effectId = 0x40;
                break;
            case OBELISK_THE_TORMENTOR:
                effectId = 0x42;
                break;
            case SLIFER_THE_SKY_DRAGON:
                effectId = 0x43;
                break;
            case THE_WINGED_DRAGON_OF_RA:
                effectId = 0x44;
                break;
            case GILFORD_THE_LIGHTNING:
                effectId = 0x45;
                break;
            case URIA_LORD_OF_SEARING_FLAMES:
                effectId = 0x46;
                break;
            case HAMON_LORD_OF_STRIKING_THUNDER:
                effectId = 0x47;
                break;
            case RAVIEL_LORD_OF_PHANTASMS:
                effectId = 0x48;
                break;
            }
            if (effectId >= 0) {
                Ov002_StartSpriteEffect(gOv002_SpriteEffects, effectId, 0, &effects->position, 0);
            }
            effects->showPopup = 1;
            effects->popupActive = 1;
            effects->step = 3;
            effects->timer = 0;
        } else {
            Sound_PlayEffect(effects->argument == SUMMON_NORMAL? 0x4c : 0x4d, -1, 0, 1);
            effects->showDetail = 1;
            effects->signalSummon = 1;
            effects->step = 4;
            effects->timer = 0;
        }
        break;
    }
    case 3:
        if ((unsigned)(effects->popupId - OBELISK_THE_TORMENTOR) <= 2) {
            if (effects->timer == 14) {
                Sound_SetVolume(gOv002_DuelScene.music, 0, 15);
            } else if (effects->timer == 30) {
                Sound_PlayEffect(0x29, -1, 0, 1);
            }
        }
        if ((unsigned)(effects->popupId - URIA_LORD_OF_SEARING_FLAMES) <= 2 &&
                effects->timer == 1) {
            Sound_SetVolume(gOv002_DuelScene.music, 0, 15);
            Sound_PlayEffect(0x2f, -1, 0, 1);
        }
        if (!(Script_GetSharedValue(1) & 2)) {
            Sound_SetVolume(gOv002_DuelScene.music, 0x7f, 15);
            effects->popupActive = 0;
            effects->step = 6;
            effects->timer = 0;
        }
        break;
    case 4: {
        int delay = Card_IsToon(effects->popupId) ? 0x3c : 0x24;
        if (effects->timer >= delay) {
            effects->step = 6;
            effects->timer = 0;
        }
        break;
    }
    case 5: {
        Ov002SpriteEffect *sprite = gOv002_SpriteEffects;
        int i, running;
        if (effects->timer == 16) {
            effects->focusSummon = 1;
            Sound_PlayEffect(0x4d, -1, 0, 1);
        } else if (effects->timer == 63) {
            effects->focusSummon = 0;
        } else if (effects->timer == 75) {
            effects->created = 0;
            Sound_PlayEffect(0x92, -1, 0, 1);
        }
        running = isFaceDownEffectRunning(sprite);
        if (!running) {
            effects->step = 6;
            effects->timer = 0;
        }
        break;
    }
    case 6:
        gOv002_DuelStatus.visible = 1;
        effects->recovery = EFFECT_RECOVERY_TICKS;
        effects->mode = DUEL_EFFECT_NONE;
        effects->showDetail = 0;
        effects->signalSummon = 0;
        effects->focusSummon = 0;
        effects->created = 0;
        return 0;
    }
    effects->timer++;
    return 1;
}
