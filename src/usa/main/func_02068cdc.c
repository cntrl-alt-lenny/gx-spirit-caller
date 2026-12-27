extern int func_02054b98(int a);
extern int func_020693e0(void *p, int addr, unsigned short port, int value);

int func_02068cdc(char *o, int host, int port, int x) {
    return func_020693e0(o + 0x4c, func_02054b98(host), ((port >> 8) & 0xff) | ((port << 8) & 0xff00), x);
}
