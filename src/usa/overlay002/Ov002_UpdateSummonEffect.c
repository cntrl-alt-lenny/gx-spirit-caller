#include "../game/ov002_animation.h"
#include "game/ov002_display_cards.h"
#include <runtime/stdio.h>

typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { char pad[0xc]; int id; short pad2[2]; short values[6]; } Result;
extern int data_ov002_022cd65c[];
extern char data_ov002_022d1330[], data_ov002_022ccee4[], data_ov002_022ccef8[];
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern int func_ov002_022b93a8(int, int cardId, int allowFallback, int player, int slot);
extern Result *Ov002_GetCardViewInfo(void *, int id, int allowFallback, int player, int slot);
extern void *Script_FindObject(Obj *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int Script_GetSharedValue(int index);
extern int Card_IsToon(int id);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Sound_SetVolume(int modeArg, int, int);

static inline int special(int id) {
    int yes = 1;

    if ((unsigned)(id - OBELISK_THE_TORMENTOR) > 2 && (unsigned)(id -
            URIA_LORD_OF_SEARING_FLAMES) > 2) {
        yes = 0;
    }
    return yes;
}

static inline int active(Ov002SpriteEffect *sprite) {
    int i;

    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, sprite++) {
        if (sprite->script && sprite->effectId == 0x41) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateSummonEffect(Ov002Animation *effects) {
    switch (effects->step) {
    case 0: {
        Ov002BoardLocation location = effects->selected;
        int area = location.area;
        int player = location.player;
        Ov002BoardCard *card = Ov002_FetchBoardCardEntry(data_ov002_022d1330, player, area,
                location.index);
        data_ov002_022d1a18.visible = 0;
        effects->popupId = card->active ? card->cardId : KURIBOH;
        effects->popupActive = 0;
        effects->showPopup = 0;
        effects->hasPopup = func_ov002_022b93a8((int)effects, effects->popupId, 0, player, area) ?
                1 : 0;
        effects->showDetail = 0;
        effects->unkD28 = 0;
        effects->unkD2C = 0;
        effects->created = effects->argument == 2 ? 1 : 0;
        effects->step = 1;
        effects->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *sprite = data_ov002_022d281c;
        int enabled, effectId;
        if (effects->timer < 15) {
            break;
        }
        if (effects->argument == 2) {
            enabled = effects->selected.player != data_ov002_022cd65c[1] ? 1 : 0;
        } else if (Card_IsToon(effects->popupId)) {
            enabled = effects->hasPopup ? 1 : 0;
        } else {
            enabled = 0;
        }
        if (effects->argument == 2) {
            effectId = 0x41;
        } else if (special(effects->popupId)) {
            effectId = 0x1d;
        } else if (Card_IsToon(effects->popupId)) {
            effectId = 0x10;
        } else if (effects->argument == 1) {
            effectId = 0x3b;
        } else {
            effectId = 0x3e;
        }
        Ov002_StartSpriteEffect(sprite, effectId, enabled, &effects->position, 0);
        if (effects->argument == 2) {
            sprintf(effects->effects[0].path, data_ov002_022ccee4, effects->popupId);
            sprintf(effects->effects[1].path, data_ov002_022ccef8);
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
        Result *result;
        if (special(effects->popupId)) {
            delay = 0x48;
        } else if (Card_IsToon(effects->popupId)) {
            delay = 0x18;
        } else if (effects->argument == 1) {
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
                Sound_SetVolume(data_ov002_022d0e4c.music, 0, 15);
            }
        }
        if (effects->timer < delay) {
            break;
        }
        result = (Result *)func_ov002_022b93a8((int)effects, effects->popupId, 0,
                effects->selected.player, effects->selected.area);
        if (!result) {
            Ov002_GetCardViewInfo(effects, effects->popupId, 1, effects->selected.player,
                    effects->selected.area);
        }
        if (result) {
            void *obj = Script_FindObject(effects->main, 1, 0);
            int effectId;
            ScriptObject_SetValue(obj, 6, result->values[0]);
            ScriptObject_SetValue(obj, 7, result->values[1]);
            ScriptObject_SetValue(obj, 8, result->values[2]);
            ScriptObject_SetValue(obj, 9, result->values[3]);
            ScriptObject_SetValue(obj, 10, result->values[4]);
            ScriptObject_SetValue(obj, 11, result->values[5]);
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
                Ov002_StartSpriteEffect(data_ov002_022d281c, effectId, 0, &effects->position, 0);
            }
            effects->showPopup = 1;
            effects->popupActive = 1;
            effects->step = 3;
            effects->timer = 0;
        } else {
            Sound_PlayEffect(effects->argument == 0 ? 0x4c : 0x4d, -1, 0, 1);
            effects->showDetail = 1;
            effects->unkD28 = 1;
            effects->step = 4;
            effects->timer = 0;
        }
        break;
    }
    case 3:
        if ((unsigned)(effects->popupId - OBELISK_THE_TORMENTOR) <= 2) {
            if (effects->timer == 14) {
                Sound_SetVolume(data_ov002_022d0e4c.music, 0, 15);
            } else if (effects->timer == 30) {
                Sound_PlayEffect(0x29, -1, 0, 1);
            }
        }
        if ((unsigned)(effects->popupId - URIA_LORD_OF_SEARING_FLAMES) <= 2 &&
                effects->timer == 1) {
            Sound_SetVolume(data_ov002_022d0e4c.music, 0, 15);
            Sound_PlayEffect(0x2f, -1, 0, 1);
        }
        if (!(Script_GetSharedValue(1) & 2)) {
            Sound_SetVolume(data_ov002_022d0e4c.music, 0x7f, 15);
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
        Ov002SpriteEffect *sprite = data_ov002_022d281c;
        int i, found;
        if (effects->timer == 16) {
            effects->unkD2C = 1;
            Sound_PlayEffect(0x4d, -1, 0, 1);
        } else if (effects->timer == 63) {
            effects->unkD2C = 0;
        } else if (effects->timer == 75) {
            effects->created = 0;
            Sound_PlayEffect(0x92, -1, 0, 1);
        }
        found = active(sprite);
        if (!found) {
            effects->step = 6;
            effects->timer = 0;
        }
        break;
    }
    case 6:
        data_ov002_022d1a18.visible = 1;
        effects->recovery = EFFECT_RECOVERY_TICKS;
        effects->mode = DUEL_EFFECT_NONE;
        effects->showDetail = 0;
        effects->unkD28 = 0;
        effects->unkD2C = 0;
        effects->created = 0;
        return 0;
    }
    effects->timer++;
    return 1;
}
