/* DwcFriends_UpdateFriends: multi-stage duel/session housekeeping tick gated on the
 * gDwcFriends global session pointer. Bails early (void) if the pointer
 * or its f_18 field is null, or if Dwc_HasError() signals busy. Runs
 * GsData_ReceiveReplies() if either func_02048300() or GsData_HasSocket() report
 * true (short-circuit OR). Then, if f_4 is set and *f_4 is set, calls
 * DwcFriends_PollPresence() (bailing early if it reports busy); if f_18/f_1e/f_8
 * pass a set of gating checks, optionally calls DwcFriends_ReconcileBuddyList(f_18,
 * f_14), then -- if f_1c >= f_14 (signed) -- marks f_1e=3 and increments
 * f_1f. Finally, if f_1f (unsigned) < 2, returns; else clears f_1f and
 * calls DwcFriends_FinishUpdate().
 *
 * Style B epilogue (pop {regs, pc}) + sub sp,#4 padding, no r3-spill ->
 * mwcc 1.2/sp4 (.legacy_sp3.c routing), not the default 2.0/sp1p5 tier. */

typedef struct S02049430 {
    char _pad0[0x4];
    void *f_4;
    unsigned int f_8;
    char _pad1[0x8];
    int f_14;
    unsigned int f_18;
    unsigned char f_1c;
    char _pad2[1];
    unsigned char f_1e;
    unsigned char f_1f;
} S02049430;

extern S02049430 *gDwcFriends;
extern int Dwc_HasError(void);
extern int func_02048300(void);
extern int GsData_HasSocket(void);
extern int GsData_ReceiveReplies(void);
extern int DwcFriends_PollPresence(void);
extern void DwcFriends_ReconcileBuddyList(unsigned int entries, int count);
extern void DwcFriends_FinishUpdate(void);

void DwcFriends_UpdateFriends(void) {
    if (gDwcFriends == 0) {
        return;
    }
    if (gDwcFriends->f_18 == 0) {
        return;
    }
    if (Dwc_HasError() != 0) {
        return;
    }

    if (func_02048300() != 0 || GsData_HasSocket() != 0) {
        GsData_ReceiveReplies();
    }

    if (gDwcFriends->f_4 != 0 && *(int *)gDwcFriends->f_4 != 0) {
        if (DwcFriends_PollPresence() != 0) {
            return;
        }
        if (gDwcFriends->f_18 != 0 && gDwcFriends->f_1e != 3 &&
            gDwcFriends->f_8 > 7) {
            if (gDwcFriends->f_1e <= 1) {
                DwcFriends_ReconcileBuddyList(gDwcFriends->f_18, gDwcFriends->f_14);
            }
            if (gDwcFriends->f_1c >= gDwcFriends->f_14) {
                gDwcFriends->f_1e = 3;
                gDwcFriends->f_1f += 1;
            }
        }
    }

    if ((unsigned int)gDwcFriends->f_1f < 2) {
        return;
    }
    gDwcFriends->f_1f = 0;
    DwcFriends_FinishUpdate();
}
