/* send_change_cipher_spec_and_finished: allocate an 0x83-byte packet via gCpsAlloc, build a
 * fixed header + several copy/dispatch sub-calls against ctx (param0->0xc),
 * then submit the packet via gCpsFree and return its result.
 * Same ctx/callback family as parse_record/CPSi_SslClose (.legacy.c). */
#include <nitro/mi.h>

typedef struct {
    char pad[0x454];
    unsigned char f_454;
    unsigned char f_455;
} Ctx02075394;

extern void *(*gCpsAlloc)(int);
extern int (*gCpsFree)(void *);
extern void func_02094688(void *dst, void *src, int n);
extern void finished_md5(void *ctx, void *p, int zero);
extern void finished_sha1(void *self, void *output, int zero);
extern void update_digest(void *context, void *data, int size);
extern char *make_ciphertext(void *ctx, void *packet);
extern int CPSi_TcpWrite2Raw(void *first, void *firstSize, int second, int secondSize,
        void *connection);

void send_change_cipher_spec_and_finished(void *param0) {
    Ctx02075394 *ctx = *(Ctx02075394 **)((char *)param0 + 0xc);
    unsigned char *buf = gCpsAlloc(0x83);
    char *r0;

    if (buf == 0) {
        ctx->f_455 = 9;
        return;
    }

    buf[0] = 0x14;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = 0;
    buf[4] = 1;
    buf[5] = 1;
    MI_CpuFill8((char *)ctx + 0x1cc, 0, 8);

    buf[6] = 0x16;
    buf[7] = 3;
    buf[8] = 0;
    buf[9] = 0;
    buf[0xa] = 0x28;
    buf[0xb] = 0x14;
    buf[0xc] = 0;
    buf[0xd] = 0;
    buf[0xe] = 0x24;
    func_02094688((char *)ctx + 0x3a4, (char *)ctx + 0x3fc, 0x58);

    finished_md5(ctx, buf + 0xf, 0);
    func_02094688((char *)ctx + 0x3fc, (char *)ctx + 0x3a4, 0x58);
    func_02094688((char *)ctx + 0x2ec, (char *)ctx + 0x348, 0x5c);

    finished_sha1(ctx, buf + 0x1f, 0);
    func_02094688((char *)ctx + 0x348, (char *)ctx + 0x2ec, 0x5c);

    update_digest(ctx, buf + 0xb, 0x28);

    r0 = make_ciphertext(ctx, buf + 6);
    CPSi_TcpWrite2Raw(buf, r0 + 6, 0, 0, param0);

    gCpsFree(buf);
}
