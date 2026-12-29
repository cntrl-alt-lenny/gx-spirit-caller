#ifndef GAME_DWC_MATCH_KEYS_H_
#define GAME_DWC_MATCH_KEYS_H_

#define DWC_KEY_FIRST 100
#define DWC_KEY_COUNT 154

typedef struct {
    unsigned char id;           /* 0 for a free entry */
    unsigned char isText;
    unsigned short unk2;
    char *name;
    const void *value;          /* the text, or a pointer to the int */
} DwcMatchKey;                  /* 12 bytes */

extern DwcMatchKey gDwcMatchKeys[DWC_KEY_COUNT];

#endif
