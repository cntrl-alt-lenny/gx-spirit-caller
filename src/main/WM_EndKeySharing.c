struct WmDataSharing;
extern int WM_EndDataSharing(struct WmDataSharing *sharing);

int WM_EndKeySharing(struct WmDataSharing *p) {
    return WM_EndDataSharing(p);
}
