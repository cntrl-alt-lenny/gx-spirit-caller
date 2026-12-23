typedef struct {
    char _0[0x10];
    int  a;
    int  b;
    unsigned short *port;
    unsigned int *addr;
} req_0206ceb8_t;

extern req_0206ceb8_t *func_0206bf20(void *a0, char *a1, int a2);
extern int func_0206ccf0(void *a);
extern int func_0206bde0(int *p, void *req);

int func_0206ce44(char *s, int a, int b, unsigned short *port, unsigned int *addr) {
    req_0206ceb8_t *r = func_0206bf20((void *)func_0206ccf0, s, 1);

    r->a = a;
    r->b = b;
    r->port = port;
    r->addr = addr;
    return func_0206bde0((int *)s, r);
}
