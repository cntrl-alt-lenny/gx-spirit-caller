#ifndef GAME_MAP_MARKS_H_
#define GAME_MAP_MARKS_H_

typedef struct {
    unsigned char area;             /* AREA_... */
    unsigned char pad;
    short x, y;                     /* pixels */
} MapMark;                          /* 6 bytes */

typedef struct {
    MapMark entries[7];
    unsigned char tail[2];  /* unexplained bytes after the seven entries */
} MapMarkEntries;

extern const MapMarkEntries gMapMarkEntries;

#endif
