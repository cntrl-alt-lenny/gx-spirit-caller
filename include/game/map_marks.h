#ifndef GAME_MAP_MARKS_H_
#define GAME_MAP_MARKS_H_

typedef struct {
    unsigned char id;   /* offset 0x0 -- ldrb (unsigned), search key */
    unsigned char pad;  /* offset 0x1 -- unread by the known consumer;
                            0x00 in all 7 records, needed for 2-byte
                            alignment of the next field */
    short x;             /* offset 0x2 -- ldrsh (signed), <<12 fixed-point */
    short y;             /* offset 0x4 -- ldrsh (signed), <<12 fixed-point */
} Entry020b5a8c;          /* sizeof == 6 */

typedef struct {
    Entry020b5a8c entries[7];
    unsigned char tail[2];  /* unexplained bytes after the seven entries */
} MapMarkEntries;

extern const MapMarkEntries gMapMarkEntries;

#endif
