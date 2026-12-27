extern volatile int data_021a4824;

void NNS_G3dGeWaitSendDL(void) {
    while (data_021a4824 != 0) { }
}
