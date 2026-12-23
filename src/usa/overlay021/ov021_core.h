/* ov021's reachable cohort looks like an ov006-style state machine: per-state enter / finalize / step
 * methods over a central state word + two subobjects.
 *
 * Central state object: gOv021_Credits (the state word; set 1/4/... by the
 * enter/finalize methods). Subobjects: gOv021_StaffRoll, gOv021_PairGame.
 */
#ifndef OV021_CORE_H
#define OV021_CORE_H

extern int  gOv021_Credits[];
extern char gOv021_StaffRoll[];
extern char gOv021_PairGame[];


/* NEW reshape lever (021aa828, 60%->100%): when a loop function rotates the
 * register assignment of its loop-counter / accumulator / struct-base, declare
 * the COUNTER and ACCUMULATOR locals BEFORE the `char *base` local — mwcc then
 * gives them the low callee-saved regs (r4/r5) and the base the high one (r6),
 * matching the orig.
 */

#endif /* OV021_CORE_H */
