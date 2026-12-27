#include "../game/ov002_command.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_RetargetSlotLinks(u16 oldSource, u16 newSource);
extern void Ov002_CopyDuelBytes(int destination, int source, int size);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
static inline u16 pack(int side, int slot) {
    return (unsigned char)side | ((unsigned char)slot << 8);
}

void Ov002_CommandShuffleMonsterSlots(void) {
    int side = COMMAND_PLAYER;
    int seed = COMMAND.a | (COMMAND.b << 16);
    int count, i;
    int mask = COMMAND.c;
    int original[5];
    int shuffled[5];
    char saved[100];

    switch (COMMAND_QUEUE.step) {
    case 0:
        count = 0;
        for (i = 0; i < 5; i++) {
            if ((mask >> i) & 1) {
                shuffled[count] = i;
                original[count] = i;
                count++;
            }
        }
        if (count <= 1) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        DUEL.randomSeed = seed;
        for (i = count - 1; i > 0; i--) {
            int j = Ov002_Random(i + 1);
            int swap = shuffled[i];
            shuffled[i] = shuffled[j];
            shuffled[j] = swap;
        }
        for (i = 0; i < count; i++) {
            Ov002_RetargetSlotLinks(pack(side, original[i]), pack(side + 2, original[i]));
        }
        for (i = 0; i < count; i++) {
            Ov002_CopyDuelBytes(
                    (int)(saved + original[i] * 20), (int)(&SLOT(side, original[i])), 20);
        }
        for (i = 0; i < count; i++) {
            Ov002_CopyDuelBytes(
                    (int)(&SLOT(side, shuffled[i])), (int)(saved + original[i] * 20), 20);
        }
        for (i = 0; i < count; i++) {
            Ov002_RetargetSlotLinks(pack(side + 2, original[i]), pack(side, shuffled[i]));
        }
        for (i = 0; i < count; i++) {
            SLOT(side, shuffled[i]).flags &= ~0x100;
        }
        Ov002_StartScreenCommand(0x27, side, mask, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x27) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
