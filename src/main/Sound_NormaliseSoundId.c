typedef struct {
    unsigned char _0;
    unsigned char kind;
    unsigned char _2[5];
    unsigned char attr;
    unsigned char _8[4];
} entry_02034a84_t;

typedef struct {
    char              _pad[0xa];
    unsigned short    first;
    char              _c[0x8];
    unsigned short    end;
    char              _16[0x1e];
    entry_02034a84_t *table;
} info_02034a84_t;

typedef struct {
    char         _pad[0x34];
    unsigned int handle;
} obj_02034a84_t;

extern info_02034a84_t gSound;
extern char gSoundEntries[];
extern char gSoundEntries_Last[];

unsigned int Sound_NormaliseSoundId(unsigned int x) {
    unsigned int kind;

    if (x & 0x8000000) {
        return x;
    }
    if (x > 0xffff) {
        if (x < (unsigned int)gSoundEntries || x > (unsigned int)gSoundEntries_Last) {
            return 0;
        }
        return ((obj_02034a84_t *)x)->handle;
    }
    kind = gSound.table[x].kind & 0xf;
    if (x < gSound.end && x >= gSound.first) {
        x |= 0x1000000;
        if (gSound.table[(unsigned short)x].attr & 0x80) {
            x |= 0x2000000;
        }
    }
    return x | 0x8000000 | (kind << 20);
}
