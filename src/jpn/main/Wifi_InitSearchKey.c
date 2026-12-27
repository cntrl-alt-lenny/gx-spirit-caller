/* Wifi_InitSearchKey — struct init: stores + one fill call */

typedef struct {
    int           f0;     /* +0x00 */
    unsigned char b4;     /* +0x04 */
    unsigned char b5;     /* +0x05 */
    unsigned char buf[0xf];/* +0x06 .. +0x14 */
    unsigned char b15;    /* +0x15 */
    unsigned char _pad_16[0x18 - 0x16];
    int           f18;    /* +0x18 */
} Obj_02033d3c;

extern int STD_CopyLString(void *dst, void *src, int size);

void Wifi_InitSearchKey(Obj_02033d3c *p, void *src, int d)
{
    p->f0 = 1;
    p->b4 = 0;
    p->b5 = 0;
    STD_CopyLString(p->buf, src, 0xf);
    p->b15 = 0;
    p->f18 = d;
}
