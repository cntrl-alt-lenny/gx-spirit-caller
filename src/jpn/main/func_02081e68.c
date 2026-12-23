/* func_02081e68: return (u16 p->f30) << 3. Leaf. */

typedef struct {
    unsigned char  _pad00[0x30];
    unsigned short f30;  /* 0x30 */
} T;

int func_02081e68(T *p) {
    return p->f30 << 3;
}
