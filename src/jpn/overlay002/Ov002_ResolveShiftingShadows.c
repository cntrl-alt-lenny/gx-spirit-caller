/* Shuffles the five monster zones of the player; 31 is one bit for each zone. */

struct Func02231f2cSelf {
    unsigned short pad0;
    unsigned short bit0  : 1;
    unsigned short rest  : 15;
};

extern void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask);

int Ov002_ResolveShiftingShadows(struct Func02231f2cSelf *self) {
    Ov002_QueueShuffleMonsterSlots(self->bit0, 31);
    return 0;
}
