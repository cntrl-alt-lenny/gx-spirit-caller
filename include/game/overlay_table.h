#ifndef GAME_OVERLAY_TABLE_H_
#define GAME_OVERLAY_TABLE_H_

typedef struct {
    int id, disableDma;
} OverlayInfo;

enum { OVERLAY_COUNT = 24 };

/* Overlay_Load indexes the same pairs from two labels, one word apart.
 * The first ID has its own label immediately before this one. */
typedef struct {
    int firstDisableDma;
    OverlayInfo remaining[OVERLAY_COUNT - 1];
} OverlayTableTail;

/* Separate relocations require the linker split inside the first of 24 records. */
extern int gOverlayTable_Id;
#define OVERLAY_TABLE ((OverlayInfo *)&gOverlayTable_Id)
extern OverlayTableTail gOverlayTable_DisableDma;

#endif
