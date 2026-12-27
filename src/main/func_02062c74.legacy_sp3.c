/* func_02062c74: validate via Gt2_BeginReliableMessage (a0, mode 3, a3+0x27, &local);
 * bail 0 if it fails, bail 1 if local came back nonzero. Otherwise copy
 * a1 and a2/a3 into a0+0x50 via Gt2_AppendBytes and report Gt2_SendLastQueuedMessage's
 * result as a bool. */

extern int Gt2_BeginReliableMessage(void *a0, int mode, int need, int *out);
extern void Gt2_AppendBytes(void *dst, void *src, unsigned int len);
extern int Gt2_SendLastQueuedMessage(void *self);

int func_02062c74(unsigned char *a0, void *a1, void *a2, int a3) {
    int local;
    if (Gt2_BeginReliableMessage(a0, 3, a3 + 0x27, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    Gt2_AppendBytes(a0 + 0x50, a1, 0x20);
    Gt2_AppendBytes(a0 + 0x50, a2, a3);
    return Gt2_SendLastQueuedMessage(a0) != 0;
}
