extern int make_ciphertext(void *ctx, void *packet);
extern int CPSi_TcpWrite2Raw(void *first, int firstSize, int second, int secondSize,
        void *connection);

void CPSi_SslShutdown(void *conn) {
    unsigned char *ctx = *(unsigned char **)((char *)conn + 12);

    if (ctx[0x455] == 8) {
        unsigned char message[28];
        int length;

        message[0] = 21;
        message[1] = 3;
        message[2] = 0;
        message[3] = 0;
        message[4] = 2;
        message[5] = 1;
        message[6] = 0;
        length = make_ciphertext(ctx, message);
        CPSi_TcpWrite2Raw(message, length, 0, 0, conn);
    }
    ctx[0x455] = 0;
}
