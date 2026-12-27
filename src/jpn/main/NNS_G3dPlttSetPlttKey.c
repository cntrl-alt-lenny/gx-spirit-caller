void NNS_G3dPlttSetPlttKey(void *p, int value) {
    *(int *)((char *)p + 0x2c) = value;
}
