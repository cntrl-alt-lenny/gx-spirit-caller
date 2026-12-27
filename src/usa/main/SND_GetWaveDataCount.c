int SND_GetWaveDataCount(void *p) {
    return *(int *)((char *)p + 0x38);
}
