extern int func_02054b98(int a);
extern int func_02069498(void *p, int addr, unsigned short port, int x, int y);

int func_02068d24(char *o, int host, int port, int x, int y) {
    return func_02069498(o + 0x4c, func_02054b98(host), ((port >> 8) & 0xff) | ((port << 8) & 0xff00), x, y);
}
