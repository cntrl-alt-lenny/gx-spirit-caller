/* ov021's reachable cohort looks like an ov006-style state machine: per-state enter / finalize / step
 * methods over a central state word + two subobjects.
 *
 * Central state object: data_ov021_021acda0 (the state word; set 1/4/... by the
 * enter/finalize methods). Subobjects: data_ov021_0222cdf4, data_ov021_0222ce64.
 */
#ifndef OV021_CORE_H
#define OV021_CORE_H

extern int  data_ov021_021acda0[];
extern char data_ov021_0222cdf4[];
extern char data_ov021_0222ce64[];


/* NEW reshape lever (021aa828, 60%->100%): when a loop function rotates the
 * register assignment of its loop-counter / accumulator / struct-base, declare
 * the COUNTER and ACCUMULATOR locals BEFORE the `char *base` local — mwcc then
 * gives them the low callee-saved regs (r4/r5) and the base the high one (r6),
 * matching the orig.
 */

#endif /* OV021_CORE_H */
