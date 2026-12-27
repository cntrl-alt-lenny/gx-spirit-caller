/* Ov002_FitsSlotGiftOfTheMartyr: if self+0xa is set, forward straight through;
 * else guard on Ov002_FitsSlotOwnTokenOrSendableMonster then scan k=0..4 (skipping arg2). */
extern int Ov002_FitsSlotOwnTokenOrSendableMonster(void *self, int, int);
extern int Ov002_FitsSlotOwnFaceUpMonsterTarget(void *effect, int player, int slot);

int Ov002_FitsSlotGiftOfTheMartyr(void *self, int arg1, int arg2) {
    int k;
    if (*(unsigned short *)((char *)self + 0xa) != 0) {
        return Ov002_FitsSlotOwnFaceUpMonsterTarget(self, arg1, arg2);
    }
    if (Ov002_FitsSlotOwnTokenOrSendableMonster(self, arg1, arg2) != 0) {
        for (k = 0; k <= 4; k++) {
            if (arg2 == k) continue;
            if (Ov002_FitsSlotOwnFaceUpMonsterTarget(self, arg1, k) != 0) return 1;
        }
    }
    return 0;
}
