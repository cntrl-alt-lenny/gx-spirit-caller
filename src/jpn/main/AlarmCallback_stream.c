struct SndStrm;
extern void StrmCallback(struct SndStrm *strm, int status);

void AlarmCallback_stream(void *a) {
    StrmCallback(a, 0x1);
}
