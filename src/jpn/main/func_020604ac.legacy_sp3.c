typedef struct Buffer { unsigned char bytes[16]; } Buffer;
extern char *data_0219e438;
extern Buffer data_020bec68;
extern signed char data_0210128c[];
extern signed char *data_02101278;
extern int DArray_GetCount(void *p);
extern void func_020540d4(void *p);
extern void func_02060d18(signed char *buf, int len);
/* The definition types the fourth argument as int, but it carries a pointer
 * to the message text here; the pointer type is needed for the match. */
extern void func_02060590(int index, int a, int b, signed char *c, int d);

/* Reports every pending request as closed, passing each one a freshly
 * decrypted copy of the message, then frees the request list. */
void func_020604ac(void) {
    Buffer buffer;
    Buffer initial;
    int i;
    if (data_0219e438 == 0) return;
    i = DArray_GetCount(data_0219e438) - 1;
    if (i >= 0) {
        initial = data_020bec68;
        do {
            buffer = initial;
            data_02101278 = data_0210128c;
            func_02060d18((signed char *)buffer.bytes, 15);
            func_02060590(i, 0, 0, (signed char *)buffer.bytes, 0);
        } while (--i >= 0);
    }
    func_020540d4(data_0219e438);
    data_0219e438 = 0;
}
