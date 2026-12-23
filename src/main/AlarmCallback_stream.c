/* AlarmCallback_stream: thunk — `StrmCallback` with r1 = mov #0x1. */

extern int StrmCallback(int a, int b, int c, int d);

int AlarmCallback_stream(int a, int _unused, int c, int d) {
    return StrmCallback(a, 0x1, c, d);
}
