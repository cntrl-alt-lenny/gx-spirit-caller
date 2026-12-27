#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char data_ov002_022ccee4[];
extern char data_ov002_022ccef8[];
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
extern int Sound_FadeOut(unsigned int id, int frames);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Sound_SetVolume(int modeArg, int arg1, int arg2);
extern int Ov002_GetFieldSpellSound(int cardId);
extern char *Ov002_FindFieldSpellEntry(int cardId);

int Ov002_UpdateFieldSpellEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->unkC48 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        int id;
        char *entry;
        int sound;
        if (self->timer == 1 && self->cardId == 0) {
            Sound_PlayEffect(0x8f, -1, 0, 1);
        }
        if (self->timer < 30) {
            break;
        }
        if (self->cardId == 0) {
            id = 0;
        } else {
            Ov002_StartSpriteEffect(data_ov002_022d281c, 0x3c, 0, 0, 0);
            id = self->cardId;
            sprintf(self->effects[3].path, data_ov002_022ccee4, id);
            sprintf(self->effects[4].path, data_ov002_022ccef8);
        }
        entry = Ov002_FindFieldSpellEntry(id);
        if (entry == 0) {
            entry = Ov002_FindFieldSpellEntry(0);
        }
        sound = *(short *)(entry + 2);
        self->fieldKind = sound;
        Script_SetSharedValue(8, sound);
        sound = Ov002_GetFieldSpellSound(self->fieldSoundCard);
        if (sound != 0) {
            Sound_FadeOut(sound, 15);
            if (self->soundDelay == 0) {
                if (Ov002_GetFieldSpellSound(self->cardId) != 0) {
                    Sound_SetVolume(data_ov002_022d0e4c.music, 0, 15);
                }
            }
            self->soundDelay = 0;
        } else {
            Sound_SetVolume(data_ov002_022d0e4c.music, 0, 15);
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
            self->soundDelay = 0xf0;
        } else {
            Sound_SetVolume(data_ov002_022d0e4c.music, 0x7f, 15);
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
        data_ov002_022d1a18.visible = 1;
        self->unkC48 = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
