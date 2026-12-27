extern int func_02054b98(int a);
extern int GsServerList_SendDirectedMessage(void *p, int addr, unsigned short port, int data,
        int len);

int GsBrowser_SendServerMessage(char *o, int host, int port, int x, int y) {
    return GsServerList_SendDirectedMessage(o + 0x4c, func_02054b98(host), ((port >> 8) & 0xff) | ((port << 8) & 0xff00), x, y);
}
