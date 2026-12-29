/* The portrait and background paths are interleaved. Two background tables
 * use the same two-digit picture format. The compiler reorders strings of equal size. */
#include "../game/ov000_story.h"

#pragma explicit_zero_data on
char gOv000_EmptySpecialBackgroundPath[4] = "";
#pragma explicit_zero_data off
char gOv000_BustupBg2Format[24] = "BustupBG/b_bg%02d.LZ5bg";
char gOv000_PersonFormatNclr[24] = "bustup/bu%03d.LZNCLR";
/* The four ExpressionFormat paths take a language suffix (e or j) after the person ID. */
char gOv000_ExpressionFormatNanr[24] = "bustup/bu%03d_%s.LZNANR";
char gOv000_ExpressionFormatNclr[24] = "bustup/bu%03d_%s.LZNCLR";
char gOv000_PersonFormatNcgr[24] = "bustup/bu%03d.LZNCGR";
char gOv000_PersonFormatNcer[24] = "bustup/bu%03d.LZNCER";
char gOv000_ExpressionFormatNcer[24] = "bustup/bu%03d_%s.LZNCER";
char gOv000_BustupMap03PaletteFormat[24] = "BustupBG/map03_%02d.5pl";
char gOv000_ExpressionFormatNcgr[24] = "bustup/bu%03d_%s.LZNCGR";
char gOv000_BustupBg3Format[24] = "BustupBG/b_bg%03d.LZ5bg";
char gOv000_PersonFormatNanr[24] = "bustup/bu%03d.LZNANR";
char gOv000_BustupMapHexPaletteFormat[28] = "BustupBG/map%02d_%02d%x.5pl";
char gOv000_BustupMapGoolsPath[28] = "BustupBG/map_gools_bg.LZ5bg";
char gOv000_BustupMap03_02ePath[28] = "BustupBG/map03_02e.LZ5bg";
char gOv000_BustupMap03Format[28] = "BustupBG/map03_%02d.LZ5bg";
char gOv000_BustupBg2HexFormat[28] = "BustupBG/b_bg%02d_%x.LZ5bg";
char gOv000_BustupBg3HexFormat[28] = "BustupBG/b_bg%03d_%x.LZ5bg";
char gOv000_BustupMap03EVariantFormat[32] = "BustupBG/map03_%02de%d.LZ5bg";
char gOv000_BustupMapMarikuPath[32] = "BustupBG/map_mariku_bg.LZ5bg";
char gOv000_BustupBg3PairHexFormat[32] = "BustupBG/b_bg%03d_%02d_%x.LZ5bg";
char gOv000_BustupMapHexVariantFormat[32] = "BustupBG/map%02d_%02d%x%d.LZ5bg";
char gOv000_BustupBg2PairFormat[32] = "BustupBG/b_bg%02d_%02d.LZ5bg";
char gOv000_BustupBg3PairFormat[32] = "BustupBG/b_bg%03d_%02d.LZ5bg";
char gOv000_BustupMapHexVariantPaletteFormat[32] = "BustupBG/map%02d_%02d%x%d.5pl";
char gOv000_BustupBg2PairHexFormat[32] = "BustupBG/b_bg%02d_%02d_%x.LZ5bg";

const SpecialBackgroundFormats gOv000_SpecialBackgroundFormats = { {
    gOv000_EmptySpecialBackgroundPath,
    gOv000_BustupMapGoolsPath,
    gOv000_BustupMapMarikuPath,
    gOv000_BustupMap03_02ePath,
    gOv000_BustupMap03EVariantFormat,
    gOv000_BustupBg2Format,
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
    gOv000_BustupBg2HexFormat,
    gOv000_BustupBg3HexFormat,
    gOv000_BustupBg2Format,
    gOv000_BustupBg3Format,
    gOv000_BustupBg2PairHexFormat,
    gOv000_BustupBg3PairHexFormat,
    gOv000_BustupBg2PairFormat,
    gOv000_BustupBg3PairFormat,
    gOv000_BustupMap03Format,
    gOv000_BustupMapHexVariantFormat,
    gOv000_BustupMapHexPaletteFormat,
    gOv000_BustupMap03PaletteFormat,
    gOv000_BustupMapHexVariantPaletteFormat,
} };
