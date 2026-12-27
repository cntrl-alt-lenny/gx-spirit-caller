/* rcv_finished: double-buffer round-trip copy + validate, twice.
 * Same ctx/callback family as send_change_cipher_spec_and_finished.legacy.c (identical
 * 0x3a4/0x3fc/0x58 and 0x2ec/0x348/0x5c copy shapes).
 */

#include <runtime/string.h>

extern void func_02094688(void *dst, void *src, int n);
extern void finished_md5(void *ctx, void *p, int zero);
extern void finished_sha1(void *self, void *output, int zero);

int rcv_finished(void *param0, void *param1) {
    char *ctx = (char *)param0;
    char local[0x14];

    func_02094688(ctx + 0x3a4, ctx + 0x3fc, 0x58);
    finished_md5(param0, local, 1);
    func_02094688(ctx + 0x3fc, ctx + 0x3a4, 0x58);

    if (memcmp(param1, local, 0x10) != 0) {
        ctx[0x455] = 9;
        return 9;
    }

    func_02094688(ctx + 0x2ec, ctx + 0x348, 0x5c);
    finished_sha1(param0, local, 1);
    func_02094688(ctx + 0x348, ctx + 0x2ec, 0x5c);

    if (memcmp((char *)param1 + 0x10, local, 0x14) != 0) {
        ctx[0x455] = 9;
        return 9;
    }

    ctx[0x455] = 6;
    return 6;
}
