#include "../game/ov002_duel.h"

struct RecF2 {
    u16 player : 1;
    u16 _rest : 15;
};

struct Ce288 {
    char _pad0[0x5b8];
    int f5b8;
};

extern struct Ce288 data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        int flags);
extern void Ov002_AppendEffectChoice(void *self, u16 val);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);

struct Self0223fc08 {
    u16 f0;
    struct RecF2 f2;
};

int Ov002_ChooseMooyanCurry(struct Self0223fc08 *self) {
    switch (data_ov002_022ce1a8.f5b8) {
    case 0: {
        int player = self->f2.player;
        if (data_ov002_022cd664[player] == 1) {
            data_ov002_022cf08c.dialogResult = 0;
        } else {
            Ov002_AskFromFourOptions(0x67, 0x196, 0x197, 0, 0, 0xf);
        }
        data_ov002_022ce1a8.f5b8++;
        return 0;
    }
    case 1: {
        Ov002_AppendEffectChoice(self, (u16)(self->f2.player ^ data_ov002_022cf08c.dialogResult));
        Ov002_RequestShowSelection(1 - self->f2.player, self->f0, data_ov002_022cf08c.dialogResult);
        data_ov002_022ce1a8.f5b8++;
        return 0;
    }
    default:
        return 1;
    }
}
