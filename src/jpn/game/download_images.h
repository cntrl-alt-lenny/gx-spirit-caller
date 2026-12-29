#ifndef GAME_DOWNLOAD_IMAGES_H_
#define GAME_DOWNLOAD_IMAGES_H_

#include "../game/fs_file.h"

/* Check download images, exchange control packets and track child consoles. */

extern int Mb_CheckLoadRange(int index, unsigned int address, unsigned int size);
extern int Mb_CheckSegmentAddress(int index, unsigned int address, unsigned int size);
extern int Mb_CountTextUnits(const unsigned short *s);
extern char *Mb_GetChildUserInfo(unsigned int x);
extern unsigned int Mb_GetGameBufferSize(FsFile *file);
extern int Mb_IsChildBootable(unsigned int child);
extern int Mb_SendControlPacket(int type, int aids);

#endif /* GAME_DOWNLOAD_IMAGES_H_ */
