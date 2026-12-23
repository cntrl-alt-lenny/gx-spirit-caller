/* func_02068aa8: build a 20-byte stack record via
 * func_020a9698(&rec, &data_02101c9c), then forward to
 * func_02068ae0(arg0, arg1, &rec). */

typedef struct { char _b[0x14]; } rec_02068b1c_t;

extern unsigned char data_02101c9c[];
extern void func_020a9698(rec_02068b1c_t *out, unsigned char *src);
extern void func_02068ae0(void *p0, void *p1, void *rec);

void func_02068aa8(void *p0, void *p1, int unused2) {
    rec_02068b1c_t rec;
    func_020a9698(&rec, data_02101c9c);
    func_02068ae0(p0, p1, &rec);
}
