extern void *SND_AllocCommand(int a);
extern void SND_PushCommand(void *p);

void PushCommand_impl(void *a, void *b, void *c, void *d, void *e) {
    void *p = SND_AllocCommand(1);
    if (p == 0) {
        return;
    }
    *(void **)((char *)p + 0x4) = a;
    *(void **)((char *)p + 0x8) = b;
    *(void **)((char *)p + 0xc) = c;
    *(void **)((char *)p + 0x10) = d;
    *(void **)((char *)p + 0x14) = e;
    SND_PushCommand(p);
}
