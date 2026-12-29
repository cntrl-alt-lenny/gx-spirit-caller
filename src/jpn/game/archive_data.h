#ifndef GAME_ARCHIVE_DATA_H_
#define GAME_ARCHIVE_DATA_H_

extern void *gFsDigestHmacKeyPointer;
extern int gFsDigestKeySize;
extern int gRomArchiveLockId;
extern char gFsDriveSeparator[4];
extern char gFsRomArchiveName[4];    /* "rom" */
extern char gFsDigestHmacKey;
extern int gFileReadDmaChannel;    /* gSound.romDmaChannel at 0x38 */

#endif /* GAME_ARCHIVE_DATA_H_ */
