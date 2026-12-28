extern int Gt2_BeginReliableMessage(void *a0, int mode, int need, int *out);
extern void Gt2_AppendBytes(void *dst, void *src, int len);
extern int Gt2_SendLastQueuedMessage(void *self);

int Gt2_SendInitialChallenge(unsigned char *a0, void *name) {
    int local;

    if (Gt2_BeginReliableMessage(a0, 1, 0x27, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    Gt2_AppendBytes(a0 + 0x50, name, 0x20);
    return Gt2_SendLastQueuedMessage(a0) != 0;
}
