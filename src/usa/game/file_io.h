#ifndef GAME_FILE_IO_H_
#define GAME_FILE_IO_H_

#include "../game/memory.h"

/* Read files and unpack compressed data. */

extern void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header);
extern unsigned int Compression_PackLz(unsigned char *src, unsigned int size, unsigned char *dst);
extern int File_Exists(const char *path);
extern int File_FitsMemory(const char *path, int alignment);
extern int File_LoadTo(const char *path, void *dst, int unused);
extern int File_ReadRomLocked(int *pos, int offset, void *buf, int count);
extern int LocalizedFile_Open(void *file, const char *path);

#endif /* GAME_FILE_IO_H_ */
