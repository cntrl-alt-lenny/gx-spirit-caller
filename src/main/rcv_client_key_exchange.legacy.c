extern void decrypt_premaster_secret(void *out, int in, int key);
extern void create_master_secret(void *ctx);
extern void cache_session(void *self, int key, int port);
extern void create_key_block(void *self);

void rcv_client_key_exchange(void *self, int b) {
    decrypt_premaster_secret(self, b, *(int *)((char *)self + 0x81c));
    create_master_secret(self);
    cache_session(self, 0, 0);
    create_key_block(self);
    *(unsigned char *)((char *)self + 0x455) = 5;
}
