#ifndef GAME_DIGEST_PADDING_H_
#define GAME_DIGEST_PADDING_H_

extern unsigned int gMd5Padding[16];    /* the padding: the byte 0x80, then zeros */
extern unsigned char gSha1Padding[64];    /* the hash padding: 0x80, then zeros */

#endif /* GAME_DIGEST_PADDING_H_ */
