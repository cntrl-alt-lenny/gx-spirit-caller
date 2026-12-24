typedef struct {
    int fd;
    short events;
    short revents;
} PollFd;

extern int SOC_Poll(PollFd *fds, unsigned int n, long long timeout);

int func_02055030(int fd, int *rd, int *wr, int *ex) {
    PollFd p;
    int r;

    p.events = 0;
    p.fd = fd;
    if (rd != 0) {
        p.events |= 1;
    }
    if (wr != 0) {
        p.events |= 8;
    }
    p.revents = 0;
    r = SOC_Poll(&p, 1, 0);
    if (r < 0) {
        return -1;
    }
    if (rd != 0) {
        if (r > 0 && (p.revents & 0x41)) {
            *rd = 1;
        } else {
            *rd = 0;
        }
    }
    if (wr != 0) {
        if (r > 0 && (p.revents & 0x8)) {
            *wr = 1;
        } else {
            *wr = 0;
        }
    }
    if (ex != 0) {
        if (r > 0 && (p.revents & 0x20)) {
            *ex = 1;
        } else {
            *ex = 0;
        }
    }
    return r;
}
