extern int SOCLi_RoundUp4(unsigned short v);
extern int SOCLi_GetSizeCommandPipe(void *settings);

int SOCLi_GetSizeSocket(void *self) {
    int acc = 0x80;
    unsigned short h;

    h = *(unsigned short *)((char *)self + 0x2);
    if (h != 0) {
        acc += 0x114;
        acc += SOCLi_RoundUp4(h);
        h = *(unsigned short *)((char *)self + 0x8);
        acc += SOCLi_RoundUp4(h);
        acc += SOCLi_GetSizeCommandPipe((char *)self + 0x10);
    }
    h = *(unsigned short *)((char *)self + 0x6);
    if (h != 0) {
        acc += 0x110;
        acc += SOCLi_RoundUp4(h);
        h = *(unsigned short *)((char *)self + 0xa);
        acc += SOCLi_RoundUp4(h);
        h = *(unsigned short *)((char *)self + 0xc);
        acc += SOCLi_RoundUp4(h);
        acc += SOCLi_GetSizeCommandPipe((char *)self + 0x14);
    }
    return acc;
}
