/* data_02102360 (32 bytes = 8 pointers). */
#include "game/prototypes.h"

extern void texmtxCalc_flag_(void *d, void *s);
extern void texmtxCalc_flagS_(void *d, void *s);
extern void texmtxCalc_flagR_(void *d, void *s);
extern void texmtxCalc_flagRS_(void *d, void *s);
extern void texmtxCalc_flagT_(void *d, void *s);
extern void texmtxCalc_flagTS_(void *d, void *s);
extern void texmtxCalc_flagTR_(void *d, void *s);

void *data_02102360[8] = {
    (void *)texmtxCalc_flag_,
    (void *)texmtxCalc_flagS_,
    (void *)texmtxCalc_flagR_,
    (void *)texmtxCalc_flagRS_,
    (void *)texmtxCalc_flagT_,
    (void *)texmtxCalc_flagTS_,
    (void *)texmtxCalc_flagTR_,
    (void *)func_02085864,
};
