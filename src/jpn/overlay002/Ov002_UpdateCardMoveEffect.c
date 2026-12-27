#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char data_ov002_022ccf0c[];
extern char data_ov002_022ccf88[];
extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index,
        void *out);

int Ov002_UpdateCardMoveEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002SpriteEffect *array = data_ov002_022d281c;
        int flags = (self->from.battlePosition ? 1 : 0) | (self->from.faceUp ? 2 : 0) |
                (self->from.area == HAND ? 4 : 0) | (self->to.battlePosition ? 16 : 0) |
                (self->to.faceUp ? 32 : 0) | (self->to.area == HAND ? 64 : 0);
        if (self->from.area == HAND) {
            self->start.y += 29;
        }
        Ov002_GetDuelEffectPosition(self, self->to.player, self->to.area, self->to.index,
                &self->end);
        if (self->to.area == HAND) {
            self->end.y += 29;
        } else {
            self->end.y += 2;
        }
        Ov002_StartSpriteEffect(array, 0x49, flags, &self->start, &self->end);
        sprintf(self->extra[0].path, data_ov002_022ccf0c, self->cardId);
        sprintf(self->extra[1].path, data_ov002_022ccf88);
        self->step = 1;
        self->timer = 0;
    }
        /* The sprite continues after the screen command completes. */
    case 1:
    case 2:
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
