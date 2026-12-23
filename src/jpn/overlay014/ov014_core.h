/* THIN for clean C: no clone families (the lone 0x7c size-pair is coincidental), and the residue is
 * dominated by the SAME Mac-lane shapes already catalogued in ov017/ov019.
 */
#ifndef OV014_CORE_H
#define OV014_CORE_H

/* Touch hit-test rect (021b33f0 / 021b3340): x/y u16, w/h u8 (+ attr u16 at
 * +0xa for the 021b3340 payload variant). */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned char w;
    unsigned char h;
} Rect;

/* --- dominant data bases ------------------------------------------------ */
extern char gOv014_Scene[];  /* scene lock/state: +0x44 transition lock */
extern char gOv014_Menu[];  /* pane-A controller struct                */
extern char gOv014_Player[];  /* pane-B controller struct                */
extern char gOv014_PlayerPalettes[];  /* render-task handle pair                 */


#endif /* OV014_CORE_H */
