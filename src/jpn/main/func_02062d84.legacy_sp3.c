extern int Gt2_BeginReliableMessage(void *a0, int mode, int need, int *out);
extern void Gt2_AppendBytes(void *dst, void *src, unsigned int len);
extern int Gt2_SendLastQueuedMessage(void *self);

int func_02062d84(unsigned char *a0, void *data, int len) {
    int local;

    if (Gt2_BeginReliableMessage(a0, 0, len + 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    Gt2_AppendBytes(a0 + 0x50, data, len);
    return Gt2_SendLastQueuedMessage(a0) != 0;
}
