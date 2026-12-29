extern unsigned char gDhcpSendBuffer[];
extern unsigned int gDhcpRequestedIpAddress;
extern unsigned char *dhcp_setcommon(unsigned char *buffer, int messageType, unsigned int *transactionId);
extern int pad_mem(int value, unsigned minimum, int dst, unsigned used);
extern unsigned int CPS_SocWrite(unsigned char *data, int size);

int dhcp_send_discover(void) {
    unsigned char *buf = gDhcpSendBuffer;
    unsigned int transactionId;
    unsigned char *p = dhcp_setcommon(buf, 1, &transactionId);

    if (gDhcpRequestedIpAddress != 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (unsigned short)(gDhcpRequestedIpAddress >> 16) >> 8;
        p[3] = gDhcpRequestedIpAddress >> 16;
        p[4] = (unsigned short)gDhcpRequestedIpAddress >> 8;
        p[5] = gDhcpRequestedIpAddress;
        p += 6;
    }
    *p = 0xff;
    CPS_SocWrite(buf,
                 pad_mem(0, 0x12c, (int)(p + 1), (unsigned)((p + 1) - buf)) - (int)buf);
    return transactionId;
}
