unsigned short OS_ReadOwnerOfLockWord(void *p) {
    return *(unsigned short *)((char *)p + 0x4);
}
