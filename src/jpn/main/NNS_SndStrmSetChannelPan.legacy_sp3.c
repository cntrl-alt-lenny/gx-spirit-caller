typedef struct {
    char pad[0x48];
    int count;
    unsigned char bytes[1];
} T_0208822c;

extern void SND_SetChannelPan(int channels, int pan);

void NNS_SndStrmSetChannelPan(T_0208822c *stream, int channel, int pan) {
    unsigned char shift;
    if (channel > stream->count - 1) {
        return;
    }
    shift = stream->bytes[channel];
    SND_SetChannelPan(1 << shift, pan);
}
