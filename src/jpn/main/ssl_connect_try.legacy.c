/* ssl_connect_try: state-machine step gated on parse_record(a)'s
 * result -- 9 means immediate success (return 1), 4 skips the retry
 * loop, otherwise retries parse_record while target->field_31==0.
 * Once out of the loop, branches on target->field_31: nonzero runs a
 * short cleanup+finalize path, zero runs a longer setup path
 * (including a conditional cache_session call gated on
 * target->field_30). Both paths converge on setting
 * target->field_455=8 and returning 0, unless mustget_change_cipher_spec_and_finished(a)
 * signals nonzero along the way (early return 1).
 *
 * legacy (sp2p3) routing: every exit is a separate pop{regs}+bx lr
 * (2-step, Style A) in the .s, not a fused pop{regs,pc}.
 */

typedef struct {
    char pad_00[0x30];
    unsigned char field_30;
    unsigned char field_31;
    char pad_32[0x455 - 0x32];
    unsigned char field_455;
} Target_t;

typedef struct {
    char pad_00[0xc];
    Target_t *target;
    char pad_10[0x18 - 0xc - 4];
    unsigned short field_18;
    int field_1c;
} Obj_02074cdc_t;

extern int send_client_hello(Obj_02074cdc_t *a);
extern int parse_record(Obj_02074cdc_t *a);
extern void create_key_block(Target_t *t);
extern int mustget_change_cipher_spec_and_finished(Obj_02074cdc_t *a);
extern void send_change_cipher_spec_and_finished(Obj_02074cdc_t *a);
extern void send_client_key_exchange(Obj_02074cdc_t *a);
extern void create_master_secret(Target_t *t);
extern void cache_session(Target_t *t, int field_1c, unsigned short field_18);

int ssl_connect_try(Obj_02074cdc_t *a) {
    Target_t *t = a->target;
    int result;

    send_client_hello(a);

L_594:
    result = parse_record(a);
    if (result == 9) {
        return 1;
    }
    if (result == 4) {
        goto L_5c4;
    }
    if (t->field_31 == 0) {
        goto L_594;
    }

L_5c4:
    if (t->field_31 == 0) {
        goto L_600;
    }

    create_key_block(t);
    if (mustget_change_cipher_spec_and_finished(a) != 0) {
        return 1;
    }
    send_change_cipher_spec_and_finished(a);
    goto L_658;

L_600:
    send_client_key_exchange(a);
    create_master_secret(t);
    if (t->field_30 != 0) {
        cache_session(t, a->field_1c, a->field_18);
    }

    create_key_block(t);
    send_change_cipher_spec_and_finished(a);
    if (mustget_change_cipher_spec_and_finished(a) != 0) {
        return 1;
    }

L_658:
    t->field_455 = 8;
    return 0;
}
