struct Ov002CardWord;
typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
struct Self {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
    unsigned short w4;
    unsigned short low6 : 8;
    unsigned short count : 8;
    unsigned short copies[1];
};
struct State { char pad[0x5a8]; int state; int index; };
extern struct State gOv002_Chain;
#include "../game/ov002_duel.h"
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveRopeOfLife(struct Self *self, struct Ov002Effect *unused1) {
    int graveIndex;
    int result;
    switch (gOv002_Chain.state) {
    case 0x80:
        result = Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, unused1);
        if (result == 0) return 0;
        Ov002_BeginEventGroup();
        gOv002_Chain.index = 0;
        return 0x7f;
    case 0x7f:
        if (gOv002_Chain.index < self->count && Ov002_CountFreeMonsterZones(self->bit0) != 0) {
            graveIndex = Ov002_FindInGrave(self->bit0, self->copies[gOv002_Chain.index]);
            if (graveIndex >= 0 && Ov002_CanSpecialSummonFromGrave(self->bit0, self->bit0, graveIndex) != 0) {
                Ov002_StartSpecialSummonAskPosition(self->bit0, &gOv002_Duel.players[self->bit0 & 1].grave[graveIndex], 1, self->w0 << 16);
            }
            gOv002_Chain.index++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
