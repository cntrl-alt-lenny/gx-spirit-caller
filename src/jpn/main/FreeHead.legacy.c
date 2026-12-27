void FreeHead(void *p) {
    void *sub = (void *)((char *)p + 0x24);
    *(unsigned int *)sub = *(unsigned int *)((char *)p + 0x18);
    *(unsigned int *)((char *)sub + 0x8) = 0;
}
