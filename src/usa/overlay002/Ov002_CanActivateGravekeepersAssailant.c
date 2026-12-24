/* Ov002_CanActivateGravekeepersAssailant: helper-call + bool. */

extern int Ov002_CountFaceUpCards(int magic);

int Ov002_CanActivateGravekeepersAssailant(void) {
    return Ov002_CountFaceUpCards(0x159d) != 0;
}
