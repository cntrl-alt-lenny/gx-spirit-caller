extern unsigned char data_0219f182[];
extern unsigned int data_0219ee20;
extern unsigned int data_0219ee0c;
extern unsigned char *dhcp_setcommon(unsigned char *buf, int type, unsigned int *out);
extern int pad_mem(int value, unsigned minimum, int dst, unsigned used);
extern unsigned int CPS_SocWrite(int data, int size);

unsigned int dhcp_send_request(int arg) {
    unsigned char *buf = data_0219f182;
    unsigned int len;
    unsigned char *p = dhcp_setcommon(buf, 3, &len);
    if (arg == 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (unsigned short)(data_0219ee20 >> 16) >> 8;
        p[3] = data_0219ee20 >> 16;
        p[4] = (unsigned short)data_0219ee20 >> 8;
        p[5] = data_0219ee20;
        p[6] = 0x36;
        p[7] = 4;
        p[8] = (unsigned short)(data_0219ee0c >> 16) >> 8;
        p[9] = data_0219ee0c >> 16;
        p[10] = (unsigned short)data_0219ee0c >> 8;
        p[11] = data_0219ee0c;
        p += 12;
    }
    *p = 0xff;
    CPS_SocWrite((int)buf, pad_mem(0, 0x12c, (int)(p + 1), (unsigned)((p + 1) - buf)) - (int)buf);
    return len;
}
