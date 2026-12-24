/* AlarmCallback_stream: thunk — `StrmCallback` with r1 = mov #0x1. */

extern void StrmCallback(int a, int b);

void AlarmCallback_stream(int a, int _unused, int c, int d) {
    StrmCallback(a, 0x1);
}
