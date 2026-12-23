/* RtcGetResultCallback: write u32 at data_021a8358+0x20. */

extern char data_021a8358[];

void RtcGetResultCallback(void *p) {
    *(void **)(data_021a8358 + 0x20) = p;
}
