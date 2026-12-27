/* auth_cert: start the transfer selected by ctx->f458 (3 or 4), then
 * run the follow-up; returns status flags (0x8000 unless f5af is set). */
typedef struct {
    unsigned char _pad_00[0x348];
    unsigned char b348[0xb4];
    unsigned char b3fc[0x5c];
    int f458;
    int f45c;
    int f460;
    int f464;
    unsigned char _pad_468[0x47c - 0x468];
    int f47c;
    unsigned char _pad_480[0x5af - 0x480];
    unsigned char f5af;
} Ctx;
extern void CPSi_md5_init(void *self);
extern void CPSi_md5_calc(void *p, int data, int len);
extern void CPSi_md5_result(void *context, void *output);
extern void CPSi_sha1_init(void *self);
extern void CPSi_sha1_calc(void *context, int data, int len);
extern void CPSi_sha1_result(void *context, void *output);
extern int get_rootCA(Ctx *c, void *key);
extern int validate_signature(Ctx *ctx, int in);

unsigned int auth_cert(Ctx *c) {
    unsigned int flag;
    void *p;
    int r;

    flag = c->f5af != 0 ? 0 : 0x8000;
    if (c->f45c == -1) {
        return flag | 4;
    }
    switch (c->f458) {
    case 3:
        p = c->b3fc;
        CPSi_md5_init(p);
        CPSi_md5_calc(p, c->f460, c->f464 - c->f460);
        CPSi_md5_result(p, (char *)c + 0x468);
        c->f47c = 0x10;
        break;
    case 4:
        p = c->b348;
        CPSi_sha1_init(p);
        CPSi_sha1_calc(p, c->f460, c->f464 - c->f460);
        CPSi_sha1_result(p, (char *)c + 0x468);
        c->f47c = 0x14;
        break;
    default:
        return flag | 3;
    }
    r = get_rootCA(c, (char *)c + 0x5b0);
    if (r == 0) {
        return flag | 1;
    }
    return flag | validate_signature(c, r);
}
