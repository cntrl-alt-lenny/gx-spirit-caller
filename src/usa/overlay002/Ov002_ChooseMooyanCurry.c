#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct RecF2 {
    u16 player : 1;
    u16 _rest : 15;
};

struct Ce288 {
    char _pad0[0x5b8];
    int f5b8;
};

extern struct Ce288 gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);

struct Self0223fc08 {
    u16 f0;
    struct RecF2 f2;
};

int Ov002_ChooseMooyanCurry(struct Self0223fc08 *self) {
    switch (gOv002_Chain.f5b8) {
    case 0: {
        int player = self->f2.player;
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = 0;
        } else {
            Ov002_AskFromFourOptions(0x67, 0x196, 0x197, 0, 0, 0xf);
        }
        gOv002_Chain.f5b8++;
        return 0;
    }
    case 1: {
        Ov002_AppendEffectChoice((Ov002Effect *)self, (u16)(self->f2.player ^ gOv002_Duel.dialogResult));
        Ov002_RequestShowSelection(1 - self->f2.player, self->f0, gOv002_Duel.dialogResult);
        gOv002_Chain.f5b8++;
        return 0;
    }
    default:
        return 1;
    }
}
