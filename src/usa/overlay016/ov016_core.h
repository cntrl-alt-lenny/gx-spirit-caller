/* STYLE like ov010/ov004: most files `extern` the sink + data base locally and
 * write the body. cached-base is MANDATORY for every global (load the base once
 * into a local, index off it; never re-load the symbol per access). Offsets are
 * DECIMAL. m2c_feed mislabels main-image 0x0210xxxx syms with the ov016 prefix
 * — use the bare name. GATE = 3-region ninja sha1 (NOT ninja check).
 *
 * DIVMOD — _s32_div_f is the runtime signed divmod (q in r0, rem in r1). Write
 *   the C `/` and `%` operators: mwcc calls the helper itself, for a variable
 *   divisor.
 */
#ifndef OV016_CORE_H
#define OV016_CORE_H

/* --- dominant data bases (extern char foo[]; base+off is the address) ----- */
extern char data_ov016_021b9024[];   /* record array, stride 10               */
extern char data_ov016_021b8e20[];   /* fn-ptr dispatch table (indexed by 9740) */
extern char data_ov016_021b95e0[];   /* record array, stride 84 (+140 field)  */
extern char data_ov016_021ba9e4[];   /* subsystem A state                     */
extern char data_ov016_021bb164[];   /* subsystem B state                     */
extern char data_ov016_021bb044[];   /* per-row built-object handles (+12 stride) */
extern char data_ov016_021b923c[];   /* number-format glyph table (OS_SPrintf) */
extern char data_ov016_021b9578[];   /* row-group-5 cell configs (stride 24) */
extern char data_ov016_021b9590[];
extern char data_ov016_021b95a8[];
extern char data_ov016_021b95c0[];


/* The `(u16 field) + k` palette arg re-reads (ldrh) per use; don't cache. */


#endif /* OV016_CORE_H */
