#ifndef GAME_GS_ENCODING_H_
#define GAME_GS_ENCODING_H_

/* Format and encode network data and update random state. */

extern unsigned char GsCipher_DecryptByte(unsigned char *s, unsigned char input);
extern void GsCipher_InitDefaultState(unsigned char *p);
extern void GsCipher_InitState(unsigned char *sbox, unsigned char *key, unsigned int keylen);
extern void Gs_EncodeBase64Variant(char *src, signed char *dst, int len, int mode);
extern void Gs_FinishDigest(void *digest, void *context);
extern void Gs_FormatHex16(const unsigned char *src, char *dst);
/* Use the generator seeded by Gs_SetRandomSeed. The upper bound is exclusive. */
extern int Gs_GetRandomInRange(int lower, int upper);
extern int Gs_NextRandom(void);
extern void Gs_ResetDigest(void *p);
extern void Gs_SetRandomSeed(int seed);
extern void Gs_SplitBase64Group(char *src, unsigned char *dst, int len);
extern unsigned int Gs_StepRandom(unsigned int seed);
extern void Gs_UpdateDigest(void *context, void *data, unsigned int size);

#endif /* GAME_GS_ENCODING_H_ */
