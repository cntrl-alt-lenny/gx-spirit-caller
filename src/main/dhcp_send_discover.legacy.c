extern unsigned char data_0219f262[];
extern unsigned int data_0219ef00;
extern unsigned char *dhcp_setcommon(unsigned char *buf, int type, int *out);
extern int pad_mem(int value, unsigned minimum, int dst, unsigned used);
extern unsigned int CPS_SocWrite(unsigned char *data, int size);

int dhcp_send_discover(void) {
    unsigned char *buf = data_0219f262;
    int len;
    unsigned char *p = dhcp_setcommon(buf, 1, &len);

    if (data_0219ef00 != 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (unsigned short)(data_0219ef00 >> 16) >> 8;
        p[3] = data_0219ef00 >> 16;
        p[4] = (unsigned short)data_0219ef00 >> 8;
        p[5] = data_0219ef00;
        p += 6;
    }
    *p = 0xff;
    CPS_SocWrite(buf, pad_mem(0, 0x12c, (int)(p + 1), (unsigned)((p + 1) - buf)) - (int)buf);
    return len;
}
