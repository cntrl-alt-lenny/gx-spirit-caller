extern int Gt2_BeginReliableMessage(void *a0, int mode, int need, int *out);
extern int Gt2_SendLastQueuedMessage(void *self);

int func_02062ba4(void *a0) {
    int local;

    if (Gt2_BeginReliableMessage(a0, 4, 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    return Gt2_SendLastQueuedMessage(a0) != 0;
}
