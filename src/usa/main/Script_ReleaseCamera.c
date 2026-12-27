extern int Script_FreeCameraMotions(void *);

int Script_ReleaseCamera(int *p) {
    if (*p == 0) {
        return 0;
    }
    *p = 0;
    Script_FreeCameraMotions(p);
    return 1;
}
