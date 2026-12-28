/* Sound_InitChannelFade - init 8-byte record: store v<<8 at +2, sign-ext reload into +0, zero +6/+4 */

typedef struct SoundChannelFade {
    short f0;
    short f2;
    short f4;
    short f6;
} SoundChannelFade;

void Sound_InitChannelFade(SoundChannelFade *p, int v)
{
    p->f2 = v << 8;
    p->f0 = p->f2;   /* forces ldrsh reload of the truncated halfword */
    p->f6 = 0;
    p->f4 = 0;
}
