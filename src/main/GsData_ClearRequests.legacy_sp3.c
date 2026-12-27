typedef struct Buffer { unsigned char bytes[16]; } Buffer;
extern char *data_0219e518;
extern Buffer data_020bed5c;
extern signed char data_0210136c[];
extern signed char *data_02101358;
extern int DArray_GetCount(void *array);
extern void DArray_FreeArray(void *p);
extern void func_02060d8c(signed char *buf, int len);
/* The definition types the fourth argument as int, but it carries a pointer
 * to the message text here; the pointer type is needed for the match. */
extern void GsData_CompleteRequest(int index, int a, int b, signed char *c, int d);

/* Reports every pending request as closed, passing each one a freshly
 * decrypted copy of the message, then frees the request list. */
void GsData_ClearRequests(void) {
    Buffer buffer;
    Buffer initial;
    int i;
    if (data_0219e518 == 0) return;
    i = DArray_GetCount(data_0219e518) - 1;
    if (i >= 0) {
        initial = data_020bed5c;
        do {
            buffer = initial;
            data_02101358 = data_0210136c;
            func_02060d8c((signed char *)buffer.bytes, 15);
            GsData_CompleteRequest(i, 0, 0, (signed char *)buffer.bytes, 0);
        } while (--i >= 0);
    }
    DArray_FreeArray(data_0219e518);
    data_0219e518 = 0;
}
