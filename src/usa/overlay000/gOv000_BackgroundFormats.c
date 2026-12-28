/* The portrait and background paths are interleaved. Two background tables
 * use the same two-digit picture format. The compiler reorders strings of equal size. */
#include "../game/ov000_story.h"

#pragma explicit_zero_data on
char data_ov000_021b6534[4] = "";
#pragma explicit_zero_data off
char data_ov000_021b65c8[24] = "BustupBG/b_bg%02d.LZ5bg";
char gOv000_PersonFormatNclr[24] = "bustup/bu%03d.LZNCLR";
/* The four ExpressionFormat paths take a language suffix (e or j) after the person ID. */
char gOv000_ExpressionFormatNanr[24] = "bustup/bu%03d_%s.LZNANR";
char gOv000_ExpressionFormatNclr[24] = "bustup/bu%03d_%s.LZNCLR";
char gOv000_PersonFormatNcgr[24] = "bustup/bu%03d.LZNCGR";
char gOv000_PersonFormatNcer[24] = "bustup/bu%03d.LZNCER";
char gOv000_ExpressionFormatNcer[24] = "bustup/bu%03d_%s.LZNCER";
char data_ov000_021b6610[24] = "BustupBG/map03_%02d.5pl";
char gOv000_ExpressionFormatNcgr[24] = "bustup/bu%03d_%s.LZNCGR";
char data_ov000_021b6628[24] = "BustupBG/b_bg%03d.LZ5bg";
char gOv000_PersonFormatNanr[24] = "bustup/bu%03d.LZNANR";
char data_ov000_021b66b0[28] = "BustupBG/map%02d_%02d%x.5pl";
char data_ov000_021b66cc[28] = "BustupBG/map_gools_bg.LZ5bg";
char data_ov000_021b6640[28] = "BustupBG/map03_02e.LZ5bg";
char data_ov000_021b665c[28] = "BustupBG/map03_%02d.LZ5bg";
char data_ov000_021b6678[28] = "BustupBG/b_bg%02d_%x.LZ5bg";
char data_ov000_021b6694[28] = "BustupBG/b_bg%03d_%x.LZ5bg";
char data_ov000_021b6728[32] = "BustupBG/map03_%02de%d.LZ5bg";
char data_ov000_021b6748[32] = "BustupBG/map_mariku_bg.LZ5bg";
char data_ov000_021b6788[32] = "BustupBG/b_bg%03d_%02d_%x.LZ5bg";
char data_ov000_021b67a8[32] = "BustupBG/map%02d_%02d%x%d.LZ5bg";
char data_ov000_021b66e8[32] = "BustupBG/b_bg%02d_%02d.LZ5bg";
char data_ov000_021b6708[32] = "BustupBG/b_bg%03d_%02d.LZ5bg";
char data_ov000_021b6768[32] = "BustupBG/map%02d_%02d%x%d.5pl";
char data_ov000_021b67c8[32] = "BustupBG/b_bg%02d_%02d_%x.LZ5bg";

const SpecialBackgroundFormats gOv000_SpecialBackgroundFormats = { {
    data_ov000_021b6534,
    data_ov000_021b66cc,
    data_ov000_021b6748,
    data_ov000_021b6640,
    data_ov000_021b6728,
    data_ov000_021b65c8,
} };

const PortraitFormats gOv000_PortraitFormats = {
    {
        gOv000_PersonFormatNcer, gOv000_PersonFormatNanr,
        gOv000_PersonFormatNcgr, gOv000_PersonFormatNclr,
    },
    {
        gOv000_ExpressionFormatNcer, gOv000_ExpressionFormatNanr,
        gOv000_ExpressionFormatNcgr, gOv000_ExpressionFormatNclr,
    },
};

const BackgroundFormats gOv000_BackgroundFormats = { {
    data_ov000_021b6678,
    data_ov000_021b6694,
    data_ov000_021b65c8,
    data_ov000_021b6628,
    data_ov000_021b67c8,
    data_ov000_021b6788,
    data_ov000_021b66e8,
    data_ov000_021b6708,
    data_ov000_021b665c,
    data_ov000_021b67a8,
    data_ov000_021b66b0,
    data_ov000_021b6610,
    data_ov000_021b6768,
} };
