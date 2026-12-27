extern int Wireless_Receive(int channel, unsigned short *out);
extern int Link_ReadKind(void);
extern int func_02034948(int channel, char *out);

int Link_Receive(int channel, void *out) {
    switch (Link_ReadKind()) {
    case 1:
        return Wireless_Receive(channel, out);
    case 2:
        return func_02034948(channel, out);
    }
    return 0;
}
