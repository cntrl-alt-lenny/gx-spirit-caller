/* CPSi_SslRead: drain/reset a connection's pending buffer via
 * tcp_read_raw_nbytes, falling back to parse_record_in_buf + a retry poll loop
 * via parse_record when nothing is pending yet. *a is an out-param
 * for the remaining byte count / buffer position; the function itself
 * also returns a computed int.
 */

struct Ctx02074b90 {
    unsigned char pad_000[0x456];
    unsigned char field_456; /* 0x456 */
    unsigned char pad_457[0x824 - 0x457];
    void *field_824;           /* 0x824 */
    int field_828;               /* 0x828 */
    int field_82c;                 /* 0x82c */
};

struct S02074b90 {
    unsigned char pad_00[0xc];
    struct Ctx02074b90 *field_c; /* 0xc */
};

extern void (*data_0219ef0c)(void *);
extern int tcp_read_raw_nbytes(void *a, int b, struct S02074b90 *conn);
extern void parse_record_in_buf(struct Ctx02074b90 *ctx, void *a);
extern int parse_record(struct S02074b90 *param0);

int CPSi_SslRead(int *a, struct S02074b90 *b) {
    struct Ctx02074b90 *ctx = b->field_c;

    if (ctx->field_824 != 0 && ctx->field_456 == 0) {
        if (tcp_read_raw_nbytes((char *)ctx->field_824 + ctx->field_82c,
                           ctx->field_828 - ctx->field_82c, b) != 0) {
            data_0219ef0c(ctx->field_824);
            ctx->field_824 = 0;
            *a = 0;
            return 0;
        }
        parse_record_in_buf(ctx, ctx->field_824);
        if (ctx->field_456 == 0) {
            ctx->field_824 = 0;
        }
    }

    while (ctx->field_824 == 0) {
        int result2 = parse_record(b);
        if (result2 == 9) {
            *a = 0;
            return 0;
        }
    }

    *a = ctx->field_828 - ctx->field_82c;
    return (int)ctx->field_824 + ctx->field_82c;
}
