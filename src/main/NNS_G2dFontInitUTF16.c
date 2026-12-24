/* NNS_G2dFontInitUTF16: p->f8=(u16)(NNSi_G2dGetUnpackedFont(arg1,p)-1); reload p->f8;
 * sel = p->f8?2:3 (if-assign); p->fa=sel; p->f4=&NNSi_G2dSplitCharUTF16. */

typedef struct {
    unsigned char  _pad00[0x04];
    unsigned short (*f4)(unsigned short **); /* 0x04 */
    unsigned char  _pad08[0x08 - 0x08];
    unsigned short f8;        /* 0x08 */
    unsigned short fa;        /* 0x0a */
} T;

extern int  NNSi_G2dGetUnpackedFont(void *file, T *p);
extern unsigned short NNSi_G2dSplitCharUTF16(unsigned short **pp);

void NNS_G2dFontInitUTF16(T *p, void *arg1) {
    int sel;
    p->f8 = (unsigned short)(NNSi_G2dGetUnpackedFont(arg1, p) - 1);
    if (p->f8 != 0)
        sel = 2;
    else
        sel = 3;
    p->fa = (unsigned short)sel;
    p->f4 = NNSi_G2dSplitCharUTF16;
}
