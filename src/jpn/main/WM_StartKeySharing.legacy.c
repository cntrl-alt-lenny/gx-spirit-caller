struct WmDataSharing;
extern int WM_StartDataSharing(struct WmDataSharing *sharing, unsigned int port, unsigned int aids,
        int stride, int isDouble);

int WM_StartKeySharing(struct WmDataSharing *sharing, int port) {
    return WM_StartDataSharing(sharing, port, 0xffff, 2, 1);
}
