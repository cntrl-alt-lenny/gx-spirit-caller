struct Ov002StatusPanel;
#include "../game/ov002_animation.h"
#include "../game/ov002_turn.h"

/* DUEL.fieldSpell, read through the label inside the duel. */
#define FIELD_SPELL (*(int *)((char *)&TURN + 0xdc))

/* The music and the picture of each result, WIN_LOCAL, WIN_OTHER and WIN_DRAW. */
enum { MUSIC_WIN = 0x2a, MUSIC_LOSS = 0x2b, MUSIC_DRAW = 0x2c, RESULT_SPRITE = 0x4c };

extern int Ov002_GetFieldSpellSound(int cardId);
extern int Sound_FadeOut(unsigned int id, int frames);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayMusic(int music, int flags, int value, int fade);
extern void Ov002_StartResultBanner(struct Ov002StatusPanel *self);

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
            int music;
            Sound_FadeOut(Ov002_GetFieldSpellSound(FIELD_SPELL), 0);
            if (result == WIN_LOCAL) {
                music = MUSIC_WIN;
            } else if (result == WIN_OTHER) {
                music = MUSIC_LOSS;
            } else {
                music = MUSIC_DRAW;
            }
            Sound_PlayMusic(music, 1, 0, -1);
        }
        if (self->timer == 40) {
            int result = self->argument;
            Ov002SpriteEffect *effects = gOv002_SpriteEffects;
            Ov002_StartSpriteEffect(effects, RESULT_SPRITE,
                    result == WIN_LOCAL ? 0 : result == WIN_OTHER ? 1 : 2, 0, 0);
        }
        if (self->timer < 300 + 20 * ((self->argument == WIN_OTHER) - (self->argument == WIN_LOCAL))) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    case 2:
        Ov002_StartResultBanner(&gOv002_DuelStatus.panel);
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
