int GetPtrOamArrayHead_(int *manager) {
    unsigned short flag = *(unsigned short *)((char *)manager + 0x2);
    if (flag & 1) {
        unsigned short f0 = *(unsigned short *)manager;
        int f4 = *(int *)((char *)manager + 0x4);
        return f4 + (f0 << 4);
    } else {
        unsigned short f0 = *(unsigned short *)manager;
        int f4 = *(int *)((char *)manager + 0x4);
        return f4 + (f0 << 3);
    }
}
