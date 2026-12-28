#ifndef GAME_SEARCH_KEY_H_
#define GAME_SEARCH_KEY_H_

/* What this console says about itself, for a search. */
typedef struct SearchKey {
    int isUsed;
    unsigned char id;                          /* in the library */
    unsigned char isText;
    char name[0x10];
    union {                         /* 0x18 */
        int value;
        char text[16];
    };
} SearchKey;                        /* 0x28 bytes */

#endif
