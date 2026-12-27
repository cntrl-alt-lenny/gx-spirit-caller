extern volatile int data_021a4744;

void NNS_G3dGeWaitSendDL(void) {
    while (data_021a4744 != 0) { }
}
