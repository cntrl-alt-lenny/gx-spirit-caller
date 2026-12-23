/* TP_WaitBusy: wait until none of the touch screen's jobs in `mask` is running. The answer of the
 * other processor clears the bits, in an interrupt. */
typedef struct {
    char pad0[0x36];
    volatile unsigned short running;
} State;

extern State data_021a82b4;

void TP_WaitBusy(int mask) {
    while (data_021a82b4.running & mask) {
    }
}
