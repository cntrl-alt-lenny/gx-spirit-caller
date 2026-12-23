/* GOOD overlay for clean C — call-wrapper / predicate / cell-builder dominated (like ov011), NOT
 * scheduling-walled (like ov020).
 */
#ifndef OV017_CORE_H
#define OV017_CORE_H

/* --- dominant data bases ------------------------------------------------ */
extern char data_ov017_021b8470[];   /* scene-A controller struct           */
extern char data_ov017_021b8794[];   /* scene-B controller struct           */
extern char data_ov017_021b8420[];   /* script state: [+0]=step idx, [+4]=t  */
extern char data_ov017_021b7f20[];   /* step-handler fn-ptr table [idx<<2]   */
extern char data_ov017_021b8128[];   /* sub-scene event table                */
extern char data_ov017_021b867c[];   /* render-job handle array [0/4/8]      */

/* controller sub-state lives at controller+0x100 (a SubState struct):
 *   +0xd0 (u16) row count   +0xd8/+0xda (u16) event-flag words
 * text-window fields per pane: +0xb8/+0x114/+0x170 (group base, 3 words each)
 * + the pending-transfer guard at +0x10c/+0x168/+0x1c4; palette bytes at
 * +0x1ce (pane A) / +0x1cf (pane B).                                        */

/* --- shared sinks (already named in the tree) --------------------------
 *   func_020060f4(&x,&y)/func_0200612c(&x,&y)   read touch / alt-input point
 *   func_02006190()/func_02006160()             pen-down? (paired w/ above)
 *   OS_SPrintf(str, font, pal)               render a text cell
 *   func_0201eee8(handle, &dst, &flag)          flush a pending VRAM transfer
 *   func_0201ef3c(&a,&b,&c, charBase, prio, 1, tbl, 1, -1, &flag)
 *                                               submit a window render job (10-arg)
 *   func_0201ed90(&out, key) -> job             register the job; store to 877c[]
 *   func_02005c44/5e20/5ca0(bg)                 BG enable/disable
 */


/* - cell-config sink (func_0201e910 10-arg, ov011 021cc7f8 lineage): 021b3ea4
 *    (box-render sink for the matched 021b3f90). func_0201e910(2, h->2c, &cfg,
 *    0, …8 stack ints); cfg = 2-int {x<<12, y<<12} local.
 *  - rect-scan loop: 021b62ec (min(arg->n,5) rows; LEVER: assign the rect
 *    consts in orig order — `int y;` declared but assigned AFTER x/w so 0x10
 *    materialises last; a y=0x10 init flips the mov order, 90%->100%).
 *  - single MMIO bitfield RMW: 021b4cb0 (0x04001000 field bit-clear; two
 *    `volatile` reads reproduce the orig's read-twice; & 0x1f00 encodable).
 */


#endif /* OV017_CORE_H */
