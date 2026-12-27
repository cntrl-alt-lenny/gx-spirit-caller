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
extern void create_key_block(Target_t *self);
extern int mustget_change_cipher_spec_and_finished(Obj_02074cdc_t *context);
extern void send_change_cipher_spec_and_finished(Obj_02074cdc_t *a);
extern void send_client_key_exchange(Obj_02074cdc_t *conn);
extern void create_master_secret(Target_t *ctx);
extern void cache_session(Target_t *t, int key, unsigned short port);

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
