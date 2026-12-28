extern int gCartridgePulledOut;
extern int (*gCardPulledOutCallback)(void);
extern void OS_HaltForever(void);
extern void CARD_TerminateForPulledOut(void);

#define PULLED_OUT_MESSAGE 0x11

/* The other processor says that the card is gone. The first time, the program ends unless the
 * callback returns 0; later messages of this kind are ignored. */
void CARDi_PulledOutCallback(int tag, unsigned int data, int flag) {
    int terminate;

    if ((data & 0x3f) == PULLED_OUT_MESSAGE) {
        if (gCartridgePulledOut != 0) {
            return;
        }
        terminate = 1;
        gCartridgePulledOut = 1;
        if (gCardPulledOutCallback != 0) {
            terminate = gCardPulledOutCallback();
        }
        if (terminate == 0) {
            return;
        }
        CARD_TerminateForPulledOut();
        return;
    }
    OS_HaltForever();
}
