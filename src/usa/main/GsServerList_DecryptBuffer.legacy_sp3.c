extern unsigned char GsCipher_DecryptByte(unsigned char *s, unsigned char input);

void GsServerList_DecryptBuffer(void *obj, unsigned char *buf, int count) {
    int i;
    for (i = 0; i < count; i++) {
        buf[i] = GsCipher_DecryptByte(obj, buf[i]);
    }
}
