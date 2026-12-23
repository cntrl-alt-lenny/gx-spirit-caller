#ifndef OV019_CORE_H
#define OV019_CORE_H

/* Touch hit-test rect (021b2628 / 021b26a0): x/y u16, w/h u8. */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned char w;
    unsigned char h;
} Rect;

/* --- dominant data bases ------------------------------------------------ */
extern char data_ov019_021b5d20[];  /* script state: [+0] step idx, [+4] timer */
extern char data_ov019_021b5a20[];  /* step-handler fn-ptr table [idx<<2]      */
extern char data_ov019_021b5d70[];  /* scene-A controller struct               */
extern char data_ov019_021b6748[];  /* scene-B controller struct               */
extern char data_02104e6c[];         /* system work: +0x928 boot/page counter   */

/* scene controller fields (a0+): +0x8 mode, +0xb8 fade flag, +0xbc slide flag,
 * +0xc4 slide offset (eased to 0x50 by 0x10), +0x440 work handle, +0x448 /
 * +0x4bc edit sub-buffers, +0x4c0 dirty, +0x4bc pending. */


#endif /* OV019_CORE_H */
