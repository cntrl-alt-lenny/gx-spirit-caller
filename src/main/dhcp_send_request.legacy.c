extern unsigned char gDhcpSendBuffer[];
extern unsigned int gDhcpRequestedIpAddress;
extern unsigned int gDhcpServerAddress;
extern unsigned char *dhcp_setcommon(unsigned char *buf, int type, unsigned int *out);
extern int pad_mem(int value, unsigned minimum, int dst, unsigned used);
extern unsigned int CPS_SocWrite(unsigned char *data, int size);

unsigned int dhcp_send_request(int arg) {
    unsigned char *buf = gDhcpSendBuffer;
    unsigned int len;
    unsigned char *p = dhcp_setcommon(buf, 3, &len);
    if (arg == 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (unsigned short)(gDhcpRequestedIpAddress >> 16) >> 8;
        p[3] = gDhcpRequestedIpAddress >> 16;
        p[4] = (unsigned short)gDhcpRequestedIpAddress >> 8;
        p[5] = gDhcpRequestedIpAddress;
        p[6] = 0x36;
        p[7] = 4;
        p[8] = (unsigned short)(gDhcpServerAddress >> 16) >> 8;
        p[9] = gDhcpServerAddress >> 16;
        p[10] = (unsigned short)gDhcpServerAddress >> 8;
        p[11] = gDhcpServerAddress;
        p += 12;
    }
    *p = 0xff;
    CPS_SocWrite(buf, pad_mem(0, 0x12c, (int)(p + 1), (unsigned)((p + 1) - buf)) - (int)buf);
    return len;
}
