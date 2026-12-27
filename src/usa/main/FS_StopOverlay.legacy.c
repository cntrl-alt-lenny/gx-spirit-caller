extern void FS_EndOverlay(int range);

int FS_StopOverlay(int x) {
    FS_EndOverlay(x);
    return 1;
}
