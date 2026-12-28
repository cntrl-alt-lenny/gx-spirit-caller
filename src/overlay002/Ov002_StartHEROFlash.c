#include "ov002_core.h"

struct FbSelf {
    u16 f0;
    u16 b0   : 1;
    u16 _pad : 5;
    u16 kind : 6;
};

extern const int gOv002_HEROFlashGraveCardIds[];
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_FindLastInGraveById(int player, int code);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);

int Ov002_StartHEROFlash(struct FbSelf *self) {
    unsigned int i;

    if (self->kind == 0x23)
        return 1;

    Ov002_BeginEventGroup();

    for (i = 0; i < 4; i++) {
        int idx = Ov002_FindLastInGraveById(self->b0, gOv002_HEROFlashGraveCardIds[i]);
        if (idx < 0)
            continue;
        {
            char *ptr = gOv002_Duel + (self->b0 & 1) * 0x868 + 0x18 + 0x400 + idx * 4;
            Ov002_QueueRemoveFromPlayByGraveCopy(self->b0, ptr, 0);
        }
    }

    Ov002_EndEventGroup();
    return 1;
}
