void NNS_G2dSetCellAnimationSpeed(void *p, int value) {
    *(int *)((char *)p + 0x10) = value;
}
