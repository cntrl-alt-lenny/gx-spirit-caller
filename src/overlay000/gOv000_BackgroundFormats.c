/* The portrait and background paths are interleaved. Two background tables
 * use the same two-digit picture format. The compiler reorders strings of equal size. */
#include "game/ov000_story.h"

#pragma explicit_zero_data on
char data_ov000_021b6614[4] = "";
#pragma explicit_zero_data off
char data_ov000_021b66a8[24] = "BustupBG/b_bg%02d.LZ5bg";
char gOv000_PersonFormatNclr[24] = "bustup/bu%03d.LZNCLR";
/* The four ExpressionFormat paths take a language suffix (e or j) after the person ID. */
char gOv000_ExpressionFormatNanr[24] = "bustup/bu%03d_%s.LZNANR";
char gOv000_ExpressionFormatNclr[24] = "bustup/bu%03d_%s.LZNCLR";
char gOv000_PersonFormatNcgr[24] = "bustup/bu%03d.LZNCGR";
char gOv000_PersonFormatNcer[24] = "bustup/bu%03d.LZNCER";
char gOv000_ExpressionFormatNcer[24] = "bustup/bu%03d_%s.LZNCER";
char data_ov000_021b66f0[24] = "BustupBG/map03_%02d.5pl";
char gOv000_ExpressionFormatNcgr[24] = "bustup/bu%03d_%s.LZNCGR";
char data_ov000_021b6708[24] = "BustupBG/b_bg%03d.LZ5bg";
char gOv000_PersonFormatNanr[24] = "bustup/bu%03d.LZNANR";
char data_ov000_021b6790[28] = "BustupBG/map%02d_%02d%x.5pl";
char data_ov000_021b67ac[28] = "BustupBG/map_gools_bg.LZ5bg";
char data_ov000_021b6720[28] = "BustupBG/map03_02e.LZ5bg";
char data_ov000_021b673c[28] = "BustupBG/map03_%02d.LZ5bg";
char data_ov000_021b6758[28] = "BustupBG/b_bg%02d_%x.LZ5bg";
char data_ov000_021b6774[28] = "BustupBG/b_bg%03d_%x.LZ5bg";
char data_ov000_021b6808[32] = "BustupBG/map03_%02de%d.LZ5bg";
char data_ov000_021b6828[32] = "BustupBG/map_mariku_bg.LZ5bg";
char data_ov000_021b6868[32] = "BustupBG/b_bg%03d_%02d_%x.LZ5bg";
char data_ov000_021b6888[32] = "BustupBG/map%02d_%02d%x%d.LZ5bg";
char data_ov000_021b67c8[32] = "BustupBG/b_bg%02d_%02d.LZ5bg";
char data_ov000_021b67e8[32] = "BustupBG/b_bg%03d_%02d.LZ5bg";
char data_ov000_021b6848[32] = "BustupBG/map%02d_%02d%x%d.5pl";
char data_ov000_021b68a8[32] = "BustupBG/b_bg%02d_%02d_%x.LZ5bg";

const SpecialBackgroundFormats gOv000_SpecialBackgroundFormats = { {
    data_ov000_021b6614,
    data_ov000_021b67ac,
    data_ov000_021b6828,
    data_ov000_021b6720,
    data_ov000_021b6808,
    data_ov000_021b66a8,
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
    data_ov000_021b6758,
    data_ov000_021b6774,
    data_ov000_021b66a8,
    data_ov000_021b6708,
    data_ov000_021b68a8,
    data_ov000_021b6868,
    data_ov000_021b67c8,
    data_ov000_021b67e8,
    data_ov000_021b673c,
    data_ov000_021b6888,
    data_ov000_021b6790,
    data_ov000_021b66f0,
    data_ov000_021b6848,
} };
