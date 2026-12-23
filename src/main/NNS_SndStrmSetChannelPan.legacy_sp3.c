typedef struct {
    char pad[0x48];
    int count;
    unsigned char bytes[1];
} T_0208822c;

extern void SND_SetChannelPan(int mask, int a1);

void NNS_SndStrmSetChannelPan(T_0208822c *p, int index, int a1) {
    unsigned char shift;
    if (index > p->count - 1) {
        return;
    }
    shift = p->bytes[index];
    SND_SetChannelPan(1 << shift, a1);
}
