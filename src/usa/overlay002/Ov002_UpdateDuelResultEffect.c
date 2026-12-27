#include "../game/ov002_animation.h"

extern char data_ov002_022d008c[];
extern int Ov002_GetFieldSpellSound(int cardId);
extern int Sound_FadeOut(int id, int frames);
extern int Sound_PlayMusic(int music, int flags, int value, int fade);
extern void Ov002_StartResultBanner(void *self);

int Ov002_UpdateDuelResultEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        self->unkC48 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer == 10) {
            int result = self->argument;
            int sound;
            Sound_FadeOut(Ov002_GetFieldSpellSound(*(int *)(data_ov002_022d008c + 0xdc)), 0);
            if (result == 1) {
                sound = 0x2a;
            } else if (result == 2) {
                sound = 0x2b;
            } else {
                sound = 0x2c;
            }
            Sound_PlayMusic(sound, 1, 0, -1);
        }
        if (self->timer == 40) {
            int result = self->argument;
            Ov002SpriteEffect *array = data_ov002_022d281c;
            Ov002_StartSpriteEffect(array, 0x4c, result == 1 ? 0 : result == 2 ? 1 : 2, 0, 0);
        }
        if (self->timer < 300 + 20 * ((self->argument == 2) - (self->argument == 1))) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    case 2:
        Ov002_StartResultBanner(&data_ov002_022d1a18);
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
