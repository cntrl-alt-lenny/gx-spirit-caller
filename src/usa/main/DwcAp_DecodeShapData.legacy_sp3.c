typedef struct {
    unsigned char order[0x18];
} perm_0203f590_t;

extern perm_0203f590_t gDwcApShapByteOrder;
extern signed char *gDwcApShapKeyPointer;
extern signed char *gDwcApShapFinalXorKey;
extern int DwcAp_DecodeBase64(unsigned char *src, unsigned char *dst, unsigned int len,
        unsigned int cap);

void DwcAp_DecodeShapData(void *in, unsigned char *out) {
    perm_0203f590_t perm = gDwcApShapByteOrder;
    unsigned char from;
    unsigned char cur;
    unsigned char next;
    unsigned char val;
    unsigned char tmp;
    int i;

    DwcAp_DecodeBase64(in, out, 0x20, 0x18);
    for (i = 0; i < 0x18; i++) {
        out[i] ^= gDwcApShapKeyPointer[i];
    }
    for (i = 0; i < 0x18; i++) {
        from = i;
        cur = from;
        val = out[i];
        while (perm.order[from] != 0xff) {
            next = perm.order[cur];
            tmp = out[next];
            out[perm.order[from]] = val;
            perm.order[cur] = 0xff;
            from = next;
            cur = next;
            val = tmp;
        }
    }
    for (i = 0; i < 0x18; i++) {
        out[i] ^= gDwcApShapFinalXorKey[i];
    }
}
