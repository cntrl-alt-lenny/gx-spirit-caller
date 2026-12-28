extern unsigned char func_02067844(void *obj, unsigned char input);

void GsServerList_DecryptBuffer(void *obj, unsigned char *buf, int count) {
    int i;
    for (i = 0; i < count; i++) {
        buf[i] = func_02067844(obj, buf[i]);
    }
}
