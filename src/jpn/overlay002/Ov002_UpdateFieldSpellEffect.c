#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

/* An entry of gFieldSpellKinds. */
typedef struct {
    u16 cardId;
    short fieldKind;
} FieldSpell;

extern char gOv002_CardPictureNameFormat[];
extern char gOv002_SharedCardEffectPath[];
extern int Script_SetSharedValue(u32 index, u32 value);
extern int Sound_FadeOut(unsigned int id, int frames);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);
extern int Ov002_GetFieldSpellSound(int cardId);
extern char *Ov002_FindFieldSpellEntry(int cardId);

/* One frame of the change to the field of cardId, or back to the default one for 0. The sound of
 * the old Field Spell fades out. A new one with a sound keeps the music silent for soundDelay
 * frames, which Ov002_UpdateDuelEffects counts down. Returns 0 at the end. */
int Ov002_UpdateFieldSpellEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->fadeOtherStatsOnDetailSide = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        int id;
        char *entry;
        int value;

        if (self->timer == 1 && self->cardId == 0) {
            Sound_PlayEffect(0x8f, -1, 0, 1);
        }
        if (self->timer < 30) {
            break;
        }
        if (self->cardId == 0) {
            id = 0;
        } else {
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x3c, 0, 0, 0);
            id = self->cardId;
            sprintf(self->effects[3].path, gOv002_CardPictureNameFormat, id);
            sprintf(self->effects[4].path, gOv002_SharedCardEffectPath);
        }
        entry = Ov002_FindFieldSpellEntry(id);
        if (entry == 0) {
            entry = Ov002_FindFieldSpellEntry(0);
        }
        value = ((FieldSpell *)entry)->fieldKind;
        self->fieldKind = value;
        Script_SetSharedValue(8, value);
        value = Ov002_GetFieldSpellSound(self->fieldSoundCard);
        if (value != 0) {
            Sound_FadeOut(value, 15);
            if (self->soundDelay == 0) {
                if (Ov002_GetFieldSpellSound(self->cardId) != 0) {
                    Sound_SetVolume(gOv002_DuelScene.music, 0, 15);
                }
            }
            self->soundDelay = 0;
        } else {
            Sound_SetVolume(gOv002_DuelScene.music, 0, 15);
        }
        if (self->cardId != 0) {
            Sound_PlayEffect(0x8f, -1, 0, 1);
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        int delay = self->cardId == 0 ? 30 : 90;
        int sound;

        if (self->cardId != 0 && self->timer == 45) {
            Sound_PlayEffect(0x90, -1, 0, 1);
        }
        if (self->timer < delay) {
            break;
        }
        self->fieldSoundCard = self->cardId;
        sound = Ov002_GetFieldSpellSound(self->fieldSoundCard);
        if (sound != 0) {
            Sound_PlayEffect(sound, -1, 30, 1);
            self->soundDelay = 240;
        } else {
            Sound_SetVolume(gOv002_DuelScene.music, 127, 15);
        }
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3:
        if (self->timer < 30) {
            break;
        }
        self->step = 4;
        self->timer = 0;
        break;
    case 4:
        gOv002_DuelStatus.visible = 1;
        self->fadeOtherStatsOnDetailSide = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
