struct WmDataSharing;
extern int WM_EndDataSharing(struct WmDataSharing *sharing);

int WM_EndKeySharing(void *p) {
    return WM_EndDataSharing(p);
}
