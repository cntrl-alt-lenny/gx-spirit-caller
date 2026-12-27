extern int WM_StartDataSharing(void *, int id, int mask, int stride, int mode);

int WM_StartKeySharing(void *sharing, int port) {
    return WM_StartDataSharing(sharing, port, 0xffff, 2, 1);
}
