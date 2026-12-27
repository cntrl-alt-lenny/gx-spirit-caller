extern int parse_record(void *self);
extern int send_server_hello(void *self);
extern void create_key_block(int self);
extern void send_change_cipher_spec_and_finished(void *self);
extern int mustget_change_cipher_spec_and_finished(void *context);

int ssl_listen_try(void *self) {
    if (parse_record(self) != 1) {
        return 1;
    }
    if (send_server_hello(self) != 0) {
        create_key_block(*(int *)((char *)self + 0xc));
        send_change_cipher_spec_and_finished(self);
        if (mustget_change_cipher_spec_and_finished(self) != 0) {
            return 1;
        }
    } else {
        if (parse_record(self) != 5) {
            return 1;
        }
        if (mustget_change_cipher_spec_and_finished(self) != 0) {
            return 1;
        }
        send_change_cipher_spec_and_finished(self);
    }
    return 0;
}
