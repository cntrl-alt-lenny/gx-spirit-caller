typedef struct {
    char _pad0[0x6];
    unsigned short x6;
} Hdr;

extern Hdr data_0219e394;
extern unsigned char data_0219e39c[];
extern unsigned char data_020ff9f8[];
extern int func_020a734c(unsigned char *p0, unsigned char *p1, int count);

int func_0205383c(signed char *name, int len, unsigned char *hdr, int *out) {
    int v;

    if (len < 7) {
        return 1;
    }
    if (func_020a734c(hdr + 4, data_0219e39c, 4) != 0) {
        return 1;
    }
    if (*(unsigned short *)(hdr + 2) != data_0219e394.x6) {
        return 1;
    }
    if (func_020a734c((unsigned char *)name, data_020ff9f8, 3) != 0) {
        return 1;
    }
    v = (name[3] << 24) & 0xff000000;
    v |= (name[4] << 16) & 0xff0000;
    v |= (name[5] << 8) & 0xff00;
    v |= name[6] & 0xff;
    *out = v;
    return 0;
}
