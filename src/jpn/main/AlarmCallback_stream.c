extern void StrmCallback(void *a, int b);

void AlarmCallback_stream(void *a) {
    StrmCallback(a, 0x1);
}
