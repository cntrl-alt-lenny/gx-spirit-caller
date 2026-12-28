extern int PM_SendUtilityCommandAsync(unsigned int cmd, int callback, int b);

int PM_SetBackLightAsync(int screen, int state, int callback, int arg) {
    int id = 0;
    if (screen == 0) {
        if (state == 1) {
            id = 6;
        }
        if (state == 0) {
            id = 7;
        }
    } else if (screen == 1) {
        if (state == 1) {
            id = 4;
        }
        if (state == 0) {
            id = 5;
        }
    } else if (screen == 2) {
        if (state == 1) {
            id = 8;
        }
        if (state == 0) {
            id = 9;
        }
    }
    if (id == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(id, callback, arg);
}
