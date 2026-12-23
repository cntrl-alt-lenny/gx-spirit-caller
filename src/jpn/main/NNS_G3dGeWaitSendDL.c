/* NNS_G3dGeWaitSendDL: spin while data_021a4744 is non-zero. */

extern volatile int data_021a4744;

void NNS_G3dGeWaitSendDL(void) {
    while (data_021a4744 != 0) { }
}
