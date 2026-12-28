/* A non-zero high byte at offset 6 switches the test from tribute to destruction. */

struct Ov002Effect;
extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(void *effect, int player, int slot);
extern int Ov002_FitsSlotTributeByStats(void *effect, int player, int slot);

int Ov002_FitsSlotBurstBreath(unsigned short *self, int a, int b) {
    if (((unsigned int)self[3] << 16) >> 24) return Ov002_FitsSlotFaceUpMonsterForMassDestruction(self, a, b);
    return Ov002_FitsSlotTributeByStats(self, a, b);
}
