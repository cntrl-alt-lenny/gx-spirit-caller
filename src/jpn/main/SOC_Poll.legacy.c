struct Socket;

typedef struct {
    struct Socket *sock;
    short events;
    short revents;
} poll_0206e5a8_t;

extern int SOCL_GetStatus(struct Socket *socket);
extern void OS_Sleep(unsigned int delay);

int SOC_Poll(poll_0206e5a8_t *fds, unsigned int n, long long timeout) {
    int finite = timeout != -1;
    poll_0206e5a8_t *p;
    unsigned int i;
    int cnt;
    int ev;
    int re;

    for (;;) {
        cnt = 0;
        p = fds;
        for (i = 0; i < n; i++, p++) {
            ev = p->events | 0xe0;
            re = SOCL_GetStatus(p->sock) & ev;
            p->revents = re;
            if (re != 0) {
                cnt++;
            }
        }
        if (cnt > 0) {
            break;
        }
        if (finite && timeout <= 0) {
            break;
        }
        OS_Sleep(1);
        timeout -= 0x20b;
    }
    return cnt;
}
