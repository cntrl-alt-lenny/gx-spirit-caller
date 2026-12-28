/* Wm_IsPictochatBeacon: does this scan result come from a PictoChat room? Its beacon has no game id,
 * and the header of its data has one of two marks and version 4.
 *
 * The original loads the mark twice. The compiler does that when only one of the two goes through a
 * pointer to const, and merges them otherwise. */
#include <nitro/os_cache.h>

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 mark;
    u16 unk02;
    u16 unk04;
    u16 version;
} Header;

typedef struct {
    u8 pad00[0x3c];
    u16 gameInfoLength;     /* 0x3c */
    u8 pad3e[6];
    int gameId;             /* 0x44 */
    u8 pad48[8];
    u8 data[8];             /* 0x50 */
} Beacon;

extern void func_02094688(const void *src, void *dst, unsigned int size);

static inline int hasSecondMark(const Header *header) { return header->mark == 0xbd8a; }

int Wm_IsPictochatBeacon(Beacon *beacon) {
    Header header;

    if (beacon == 0) {
        return 0;
    }
    if (beacon->gameInfoLength == 0) {
        return 0;
    }
    func_02094688(beacon->data, &header, sizeof(header));
    DC_StoreRange(&header, sizeof(header));
    if (beacon->gameId == 0 && (header.mark == 0x2348 || hasSecondMark(&header)) &&
        header.version == 4) {
        return 1;
    }
    return 0;
}
