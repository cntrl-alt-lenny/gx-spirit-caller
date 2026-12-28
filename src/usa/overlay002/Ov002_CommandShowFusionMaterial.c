#include "../game/ov002_command.h"

typedef struct {
    int raw;
} Packed;
extern Packed gOv002_CardListCards[];
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
static inline int pack(u16 hi, u16 lo) {
    return lo | (hi << 16);
}

/* Save a material before the fusion display. */
void Ov002_CommandShowFusionMaterial(void) {
    int player = COMMAND_PLAYER;
    int area = COMMAND.a;
    int materialIndex = COMMAND.b;
    int copy = COMMAND.c;

    gOv002_CardListCards[materialIndex] = *(Packed *)Ov002_GetCardWordByCopy(copy);
    Ov002_StartScreenCommand(0x2b, player, area, pack(materialIndex, copy));
    COMMAND_QUEUE.active = 0;
}
