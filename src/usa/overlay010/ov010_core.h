/* STYLE like ov004/ov011: most files `extern` the sink + data base locally and
 * write the body. cached-base is MANDATORY for every global (load the base once
 * into a local, index off it). Offsets are DECIMAL. m2c_feed mislabels
 * main-image 0x0210xxxx syms with the ov010 prefix — use the bare name.
 * GATE = 3-region ninja sha1 (NOT ninja check — benign label drift).
 */
#ifndef OV010_CORE_H
#define OV010_CORE_H

/* --- dominant data bases (extern char foo[]; base+off is the address) ----- */
extern char data_ov010_021b8c08[];   /* view/mode state struct               */
extern char data_ov010_021b8c44[];   /* message-window fade state (+100/+104) */
extern char data_ov010_021b9784[];   /* object-manager A (handle at +144)    */
extern char data_ov010_021b90b4[];   /* object-manager B (handles +296/+300) */
extern char data_ov010_021b9160[];   /* panel/cursor state A (sel +0, flags +544) */
extern char data_ov010_021b9790[];   /* panel/cursor state B (sib of 9260)   */
extern char data_ov010_021b97f0[];   /* config record                       */
extern char data_ov010_021b97a8[];   /* config record                       */
extern char data_ov010_021b9160[];
extern char data_ov010_021b9790[];

/* --- shared sinks (extern from existing decls) ----------------------------
 *   _s32_div_f(a, b)                    signed divmod helper (see DIVMOD below)
 *   func_ov005_021ac8c0 / 021ab028      ov005 metric accessors
 *   func_ov005_021ab238/3a0/3b4(h, x)   ov005 handle ops
 *
 * DIVMOD — _s32_div_f is the runtime signed divmod (q in r0, rem in r1). Write
 *   the C `/` and `%` operators: mwcc calls the helper itself, for a variable
 *   divisor.
 */


#endif /* OV010_CORE_H */
