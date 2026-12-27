#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    char pad[0x1914];
    u32 mode, size, capacity, middle, end;
    char pad1928[8];
    u32 arg, paletteCapacity, source, length;
} State;

typedef struct {
    char pad[0x914];
    u32 mode;
} StateAlias;

extern State data_0218cbc8;
extern StateAlias data_0218dbc8;

int TextureVram_Init(u16 textureBanks, u16 paletteBanks, u32 size, u32 source, u32 arg) {
    State *state = &data_0218cbc8;

    GX_SetBankForTex(textureBanks);
    GX_SetBankForTexPltt(paletteBanks);
    Fill32(0, state, 0x3148);
    data_0218dbc8.mode = 1;
    switch (textureBanks) {
    case 0:
        state->capacity = 0;
        break;
    case 1:
    case 2:
    case 4:
    case 8:
        state->capacity = 0x20000;
        break;
    case 3:
    case 5:
    case 6:
    case 9:
    case 10:
    case 12:
        state->capacity = 0x40000;
        break;
    case 7:
    case 11:
    case 13:
    case 14:
        state->capacity = 0x60000;
        break;
    case 15:
        state->capacity = 0x80000;
        break;
    }
    switch (paletteBanks) {
    case 0:
        state->paletteCapacity = 0;
        break;
    case 0x20:
    case 0x40:
        state->paletteCapacity = 0x4000;
        break;
    case 0x60:
        state->paletteCapacity = 0x8000;
        break;
    case 0x10:
        state->paletteCapacity = 0x10000;
        break;
    case 0x30:
        state->paletteCapacity = 0x14000;
        break;
    case 0x70:
        state->paletteCapacity = 0x18000;
        break;
    }
    state->arg = arg;
    if (size != 0) {
        if (state->capacity < 0x40000) {
            return 0;
        }
        state->mode = 2;
        if (state->capacity == 0x40000) {
            state->source = source;
            state->length = size;
            state->size = size;
            state->capacity = 0x20000;
            state->middle = 0x20000 + (size >> 1);
            state->end = 0x40000;
        } else if (state->capacity == 0x60000 || state->capacity == 0x80000) {
            u32 end = 0x60000;

            if (state->capacity == 0x80000) {
                end = 0x80000;
            }
            state->source = source;
            state->length = size;
            state->size = size;
            state->capacity = 0x20000;
            state->middle = 0x20000 + (size >> 1);
            state->end = end;
        } else {
            return 0;
        }
    }
    return 1;
}
