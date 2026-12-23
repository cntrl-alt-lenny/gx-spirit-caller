/* func_020a6830: does this scan result come from a PictoChat room? Its beacon has no game id, and
 * the header of its data has one of two marks and version 4.
 *
 * The original loads the mark twice. The compiler does that when only one of the two goes through a
 * pointer to const, and merges them otherwise. */
#include <nitro/os_cache.h>

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 mark;
    u16 field2;
    u16 field4;
    u16 version;
} Header;

typedef struct {
    u8 pad0[0x3c];
    u16 length;
    u8 pad3e[6];
    int gameId;
    u8 pad48[8];
    u8 data[8];
} Beacon;

extern void func_02094688(const void *src, void *dst, unsigned int size);

static inline int isSwapped(const Header *h) { return h->mark == 0xbd8a; }

int func_020a6830(Beacon *p) {
    Header header;

    if (p == 0) return 0;
    if (p->length == 0) return 0;
    func_02094688(p->data, &header, sizeof(header));
    DC_StoreRange(&header, sizeof(header));
    if (p->gameId == 0 && (header.mark == 0x2348 || isSwapped(&header)) && header.version == 4)
        return 1;
    return 0;
}
