/* Mb_LoadGameImage: fills an MbImage of `size` bytes from a program file, or from the running
 * program itself if `file` is 0. What does not fit is loaded later, in blocks. 0 if `size` is too
 * small or the file has no whole header; the later reads are not checked. */
#include "../game/download_play.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef unsigned int u32;

#define BLOCK_SIZE 0x4400
#define DEFAULT_USED_SIZE 0x1000000
#define RETURN_INSTRUCTION 0xe12fff1e   /* bx lr */

typedef struct {
    u32 start;                  /* 0x0: in the file */
    u32 source;                 /* 0x4: both so that adding a place in the file gives the address */
    u32 dest;                   /* 0x8 */
    u32 size;                   /* 0xc */
} ImageRegion;

typedef struct {
    u32 start;
    volatile u32 size;          /* 0 ends the list */
} ImageRange;

struct FSArchive;

extern ImageRange *gMbRunningImageRange;       /* taken from the running program, not from the file */
extern char gMbRomArchiveName[];            /* "rom" */
extern struct FSArchive *FS_FindArchive(const char *name, int length);
extern int FS_OpenFileDirect(int *file, int archive, int start, int end, int);
extern void Mb_UpdateImageRange(ImageRegion *region, u32 start, u32 end, int clears);
extern void AutoloadCallback(void);

int Mb_LoadGameImage(MbFile *file, MbImage *image, u32 size) {
    MbRomHeader *header = &image->header;
    int isLoaded = 0;

    if (size >= 0x164) {
        u32 room = size;
        unsigned char *out = (unsigned char *)image;
        int isRunningProgram = 0;
        MbCache *cache = 0;
        u32 *starts = 0;
        int offset;
        int usedSize;
        MbFile ownFile;
        ImageRegion region;

        out += MB_ROM_HEADER_SIZE;
        room -= MB_ROM_HEADER_SIZE;
        if (file) {
            offset = file->position - file->top;
            if (FS_ReadFile(file, header, MB_ROM_HEADER_SIZE) < MB_ROM_HEADER_SIZE) {
                room = 0;
            }
            usedSize = header->usedSize;
            if (usedSize == 0) {
                usedSize = DEFAULT_USED_SIZE;
            }
        } else {
            MbRomHeader *running = MB_RUNNING_HEADER;

            usedSize = running->usedSize;
            if (usedSize == 0) {
                usedSize = DEFAULT_USED_SIZE;
            }
            isRunningProgram = 1;
            FS_InitFile(&ownFile);
            FS_OpenFileDirect((int *)&ownFile, (int)FS_FindArchive(gMbRomArchiveName, 3), 0,
                usedSize + MB_TRAILER_SIZE, -1);
            file = &ownFile;
            offset = ownFile.position - ownFile.top;
            func_02094688(running, header, MB_ROM_HEADER_SIZE);
            header->cardControl |= 0x00406000;
        }
        if (room >= MB_TRAILER_SIZE) {
            FS_SeekFile(file, offset + usedSize, 0);
            FS_ReadFile(file, out, MB_TRAILER_SIZE);
            out += MB_TRAILER_SIZE;
            room -= MB_TRAILER_SIZE;
        } else {
            room = 0;
        }
        if (room >= sizeof(MbCache)) {
            int n;
            const signed char *name;

            Mb_ResetCache(cache = (MbCache *)out);
            out += sizeof(MbCache);
            room -= sizeof(MbCache);
            Mb_AddCacheRange((char *)cache, 0, MB_ROM_HEADER_SIZE, (unsigned char *)header,
                MB_CACHE_KEPT);
            name = (const signed char *)file->archive;
            for (n = 0; n < 3 && name[n] != 0; n++) {
            }
            func_02094688(name, cache->archiveName, n);
            cache->archiveNameLength = n;
        } else {
            room = 0;
        }
        if (room >= 4 * sizeof(u32)) {
            *(u32 *)out = 0;
            ((u32 *)out)[1] = header->arm9Offset + (offset + file->top);
            ((u32 *)out)[2] = header->arm7Offset + (offset + file->top);
            starts = (u32 *)out;
            out += 4 * sizeof(u32);
            room -= 4 * sizeof(u32);
        } else {
            room = 0;
        }
        if (room >= header->arm9Size + header->arm7Size) {
            u32 top = file->top;

            FS_SeekFile(file, starts[1] - top, 0);
            FS_ReadFile(file, out, header->arm9Size);
            Mb_AddCacheRange((char *)cache, starts[1], header->arm9Size, out, MB_CACHE_KEPT);
            out += header->arm9Size;
            FS_SeekFile(file, starts[2] - top, 0);
            FS_ReadFile(file, out, header->arm7Size);
            Mb_AddCacheRange((char *)cache, starts[2], header->arm7Size, out, MB_CACHE_KEPT);
            isLoaded = 1;
        } else if (room >= 3 * BLOCK_SIZE) {
            u32 top = file->top;
            u32 start = starts[1];

            FS_SeekFile(file, start - top, 0);
            FS_ReadFile(file, out, BLOCK_SIZE);
            Mb_AddCacheRange((char *)cache, start, BLOCK_SIZE, out, MB_CACHE_KEPT);
            FS_SeekFile(file, start + BLOCK_SIZE - top, 0);
            FS_ReadFile(file, out + BLOCK_SIZE, BLOCK_SIZE);
            Mb_AddCacheRange((char *)cache, start + BLOCK_SIZE, BLOCK_SIZE,
                out + BLOCK_SIZE, MB_CACHE_REPLACEABLE);
            FS_SeekFile(file, start + 2 * BLOCK_SIZE - top, 0);
            FS_ReadFile(file, out + 2 * BLOCK_SIZE, BLOCK_SIZE);
            Mb_AddCacheRange((char *)cache, start + 2 * BLOCK_SIZE, BLOCK_SIZE,
                out + 2 * BLOCK_SIZE, MB_CACHE_REPLACEABLE);
            isLoaded = 1;
        }
        FS_SeekFile(file, offset, 0);
        if (isRunningProgram) {
            FS_CloseFile(&ownFile);
            if (isLoaded) {
                ImageRange *range = gMbRunningImageRange;

                region.start = header->arm9Offset;
                region.source = header->arm9Address - header->arm9Offset;
                region.dest = (u32)cache->blocks[1].data - header->arm9Offset;
                region.size = size;
                Mb_UpdateImageRange(&region, 0x4000, 0x8000, 1);
                while (range->size) {
                    Mb_UpdateImageRange(&region, range->start, range->start + range->size, 0);
                    range++;
                }
                {
                    /* the copy's AutoloadCallback does nothing but return */
                    u32 callbackOffset = (u32)AutoloadCallback - header->arm9Address;
                    char *code = (char *)cache->blocks[1].data;

                    code += callbackOffset;
                    *(u32 *)code = RETURN_INSTRUCTION;
                }
            }
        }
        if (isLoaded) {
            DC_FlushRange(image, size);
        }
    }
    return isLoaded;
}
