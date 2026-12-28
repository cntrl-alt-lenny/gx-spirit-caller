extern int Wireless_Receive(int channel, unsigned short *out);
extern int Link_ReadKind(void);
extern int Wifi_Receive(int channel, char *out);

int Link_Receive(int channel, void *out) {
    switch (Link_ReadKind()) {
    case 1:
        return Wireless_Receive(channel, out);
    case 2:
        return Wifi_Receive(channel, out);
    }
    return 0;
}
