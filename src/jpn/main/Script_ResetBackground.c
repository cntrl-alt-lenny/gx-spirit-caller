#include "../game/script_objects.h"

#include "../game/vram_banks.h"

typedef enum {
    SCR_256x256, SCR_512x256, SCR_256x512, SCR_512x512
} ScreenSize;

typedef enum {
    COLOR_16, COLOR_256
} ColorMode;

typedef enum {
    SCR_BASE_0000, SCR_BASE_0800, SCR_BASE_1000, SCR_BASE_1800, SCR_BASE_2000, SCR_BASE_2800,
        SCR_BASE_3000
} ScreenBase;

typedef enum {
    CHR_BASE_00000, CHR_BASE_04000, CHR_BASE_3c000 = 15
} CharBase;

typedef enum {
    EXT_PLTT_01, EXT_PLTT_23
} ExtPltt;

extern int Script_QueueBackgroundLoad(ScriptBackground *background);
extern int Script_UpdateBackgroundPlanes(ScriptBackground *background);
extern int Script_SetBackgroundPriority(ScriptBackground *o);
extern unsigned int Vram_GetBgExtPaletteBanks(void);

#define REG16(addr) (*(u16 *)(addr))

static inline void SetBG0Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr,
    ExtPltt ext) {
    REG16(0x04000008) = (u16)((REG16(0x04000008) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2) | (ext << 13));
}

static inline void SetBG1Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr,
    ExtPltt ext) {
    REG16(0x0400000a) = (u16)((REG16(0x0400000a) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2) | (ext << 13));
}

static inline void SetBG2Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr) {
    REG16(0x0400000c) = (u16)((REG16(0x0400000c) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2));
}

static inline void SetBG3Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr) {
    REG16(0x0400000e) = (u16)((REG16(0x0400000e) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2));
}

static inline void SetSubBG0Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr,
    ExtPltt ext) {
    REG16(0x04001008) = (u16)((REG16(0x04001008) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2) | (ext << 13));
}

static inline void SetSubBG1Control(ScreenSize size, ColorMode color, ScreenBase scr, CharBase chr,
    ExtPltt ext) {
    REG16(0x0400100a) = (u16)((REG16(0x0400100a) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2) | (ext << 13));
}

static inline void SetSubBG2Control(ScreenSize size, ColorMode color, ScreenBase scr,
    CharBase chr) {
    REG16(0x0400100c) = (u16)((REG16(0x0400100c) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2));
}

static inline void SetSubBG3Control(ScreenSize size, ColorMode color, ScreenBase scr,
    CharBase chr) {
    REG16(0x0400100e) = (u16)((REG16(0x0400100e) & BGCNT_KEEP) | (size << 14) | (color << 7) | (scr <<
        8) | (chr << 2));
}

int Script_ResetBackground(ScriptBackground *background, ScriptBackgroundData *data) {
    ScriptObjectState saved = background->state;
    int layer = background->layer;
    u32 bank;

    Fill32(0, background, sizeof(*background));
    background->state = saved;
    background->layer = layer;
    background->data = *data;
    background->pos = data->pos;
    background->visible = 1;
    background->hasData = 1;
    background->active = 1;
    background->motion.slot = -1;
    background->motion.active = 0;
    bank = (data->flags & 2) ? (u32)data->tileOffset >> 14 : 0;
    switch (background->layer) {
    case 0:
        SetBG0Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_0000,
            (CharBase)(bank + 1), Vram_GetBgExtPaletteBanks() == VRAM_BANK_F ? EXT_PLTT_01 : EXT_PLTT_23);
        break;
    case 1:
        SetBG1Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_1000,
            (CharBase)(bank + 1), Vram_GetBgExtPaletteBanks() == VRAM_BANK_F ? EXT_PLTT_01 : EXT_PLTT_23);
        break;
    case 2:
        SetBG2Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_2000,
            (CharBase)(bank + 1));
        break;
    case 3:
        SetBG3Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_3000,
            (CharBase)(bank + 1));
        break;
    case 4:
        SetSubBG0Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_0000,
            (CharBase)(bank + 1), EXT_PLTT_23);
        break;
    case 5:
        SetSubBG1Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_1000,
            (CharBase)(bank + 1), EXT_PLTT_23);
        break;
    case 6:
        SetSubBG2Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_2000,
            (CharBase)(bank + 1));
        break;
    case 7:
        SetSubBG3Control((ScreenSize) data->screenSize, (ColorMode) data->colourMode, SCR_BASE_3000,
            (CharBase)(bank + 1));
        break;
    }
    Script_SetBackgroundPriority(background);
    Script_UpdateBackgroundPlanes(background);
    GraphicsLoad_Init(&background->load);
    background->load.x = background->pos.x >> 4;
    background->load.y = background->pos.y >> 4;
    background->load.map = 0;
    background->load.tileOffset = (data->flags & 4) ? -1 : data->tileOffset - (bank << 14);
    background->load.paletteOffset = (data->flags & 8) ? -1 : (short)data->paletteOffset;
    background->load.useExtendedPalette = (u16)((data->flags & 1) ? 1 : 0);
    switch (background->layer) {
    case 0:
        background->load.layer = LAYER_BG0;
        background->load.extendedSlot = Vram_GetBgExtPaletteBanks() == VRAM_BANK_F ? 0 : 2;
        break;
    case 1:
        background->load.layer = LAYER_BG1;
        background->load.extendedSlot = Vram_GetBgExtPaletteBanks() == VRAM_BANK_F ? 1 : 3;
        break;
    case 2:
        background->load.layer = LAYER_BG2;
        background->load.extendedSlot = 2;
        break;
    case 3:
        background->load.layer = LAYER_BG3;
        background->load.extendedSlot = 3;
        break;
    case 4:
        background->load.layer = LAYER_DB_BG0;
        background->load.extendedSlot = 2;
        break;
    case 5:
        background->load.layer = LAYER_DB_BG1;
        background->load.extendedSlot = 3;
        break;
    case 6:
        background->load.layer = LAYER_DB_BG2;
        background->load.extendedSlot = 2;
        break;
    case 7:
        background->load.layer = LAYER_DB_BG3;
        background->load.extendedSlot = 3;
        break;
    }
    Script_QueueBackgroundLoad(background);
    return 1;
}
