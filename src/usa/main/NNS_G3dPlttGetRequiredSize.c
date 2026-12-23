/* NNS_G3dPlttGetRequiredSize: return (u16 p->f30) << 3. Leaf. */

typedef struct {
    unsigned char  _pad00[0x30];
    unsigned short f30;  /* 0x30 */
} T;

int NNS_G3dPlttGetRequiredSize(T *p) {
    return p->f30 << 3;
}
