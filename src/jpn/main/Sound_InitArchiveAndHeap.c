#include "../game/sound_buffers.h"
#include "game/fs_file.h"
#include <runtime/string.h>
#include "../game/sound_state.h"
#include "../game/library_objects.h"

typedef unsigned int u32;

/* The start of the caller's memory holds the stacks of the two threads, then the header. */
#define STACK_SIZE 0x600
#define HEADER_OFFSET (2 * STACK_SIZE)
#define CAPTURE_SIZE 0x3000
#define HEADER_MAGIC 0x130

extern SndArc gSoundArchive;
extern char *gSoundStreamStack;                 /* the stack of the stream thread */
extern void Sound_ResetState(void);
struct OSThread;
extern struct OSThread *Sound_StartLoaderThread(char *stack, int size, int priority);
extern void Sound_SetThreadWakeup(int flag);
/* sets up loading: the block list, the read slots and the requests */
extern int Sound_InitLoadState(const char *path, const char *vowPath);
extern void Sound_InitStreaming(int priority);
extern int Heap_SetBestFit(char *self, int newval);
extern void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, unsigned short flags);
extern int Heap_TrimUnusedTail(FndHeapHead *heap);
extern void NNS_SndSetMonoFlag(int n);
extern void NNS_SndInit(void);
extern void Snd_StartCaptureThread(int prio);
extern void NNS_SndArcInit(SndArc *arc, const char *path, SndHeap *heap, int loadSymbols);
extern void *NNS_SndHeapCreate(char *ptr, int size);
extern void func_0208c758(void); /* does nothing */
extern int Fs_OpenDirectoryByPath(void *file, const char *path);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern int FS_ConvertPathToFileID(FsFileId *id, const char *path);
extern void *Fs_GetRomDmaChannel(void);
extern int Runtime_GetStringLength(const char *s); /* the length */

/* Open the sound directory and create the heap in caller-supplied memory.
 * A null path clears the sound flags. A negative size omits the capture buffer. */
int Sound_InitArchiveAndHeap(char *path, char *memory, int size, int priority, int loadPriority) {
    FsFile file;
    FsFileId fileId;
    u32 captureSize;
    char *memoryStart;
    u32 start;
    char *end;
    u32 available;
    u32 blockSize;
    void *pool;
    SoundArchiveHeader *header;
    char *stack;

    if (!path) {
        gSound.flags = 0;
        return 1;
    }
    captureSize = CAPTURE_SIZE;
    if (size < 0) {
        size = -size;
        captureSize = 0;
    }
    gSound.memorySize = size;
    gSound.unk0e = -1;
    gSound.unk10 = -1;
    gSound.unk02 = 0;
    memoryStart = memory;
    if (gSound.flags & SOUND_STATE_RUNNING) {
        return 1;
    }
    func_0208c758();
    NNS_SndInit();
    NNS_SndSetMonoFlag(0);
    gSound.romDmaChannel = Fs_GetRomDmaChannel();
    gSoundCaptureSettings.priority = priority;
    /* The path buffers are in .rodata in the image, but the game writes them in RAM. */
    strcpy((char *)gSoundArchivePath, path);
    strcpy((char *)gSoundHeaderPath, path);
    strcpy((char *)gSoundArchivePathBuffer, path);
    FS_InitFile(&file);
    if (!Fs_OpenDirectoryByPath(&file, path)) {
        return 0;
    }
    if ((u32)Runtime_GetStringLength(path) >= 0x20) {
        return 0;
    }
    /* Append the three file names to the directory path. */
    strcat((char *)gSoundArchivePathBuffer, gSoundVowFileName);
    strcat((char *)gSoundHeaderPath, gSoundArchiveHeaderSuffix);
    strcat((char *)gSoundArchivePath, gSoundDataFileName);
    if (!FS_ConvertPathToFileID(&fileId, gSoundArchivePath)) {
        return 0;
    }
    gSound.loadStack = memory;
    Sound_SetThreadWakeup(1);
    Sound_StartLoaderThread(memory, STACK_SIZE, loadPriority);
    start = (u32)memory;
    end = memory + STACK_SIZE;
    stack = end;
    end = memory + HEADER_OFFSET;
    size = gSound.memorySize - ((u32)end - (u32)memory);
    gSoundStreamStack = stack;
    FS_InitFile(&file);
    gSound.header = (SoundArchiveHeader *)(memory + HEADER_OFFSET);
    if (!FS_ConvertPathToFileID(&fileId, gSoundHeaderPath)) {
        return 0;
    }
    if (!FS_OpenFileFast(&file, fileId)) {
        return 0;
    }
    if (FS_ReadFile(&file, memory + HEADER_OFFSET, sizeof(SoundArchiveHeader))
        != sizeof(SoundArchiveHeader)) return 0;
    if (((SoundArchiveHeader *)(memory + HEADER_OFFSET))->magic != HEADER_MAGIC) {
        return 0;
    }
    header = (SoundArchiveHeader *)(memory + HEADER_OFFSET);
    blockSize = ((SoundArchiveHeader *)(memory + HEADER_OFFSET))->size;
    gSound.musicCount = header->musicCount;
    gSound.effectCount = header->effectCount;
    gSound.effectEnd = gSound.musicCount + gSound.effectCount;
    gSound.table = (char *)header + ((SoundArchiveHeader *)(memory + HEADER_OFFSET))->tableOffset;
    gSound.defs = (SoundDef *)(gSound.table
        + ((SoundArchiveHeader *)(memory + HEADER_OFFSET))->tableSize);
    if ((u32)size < blockSize) {
        return 0;
    }
    /* the block that follows the head is read over the head */
    if (blockSize != FS_ReadFile(&file, header, blockSize)) {
        return 0;
    }
    FS_CloseFile(&file);
    memory = (char *)(((u32)(memory + HEADER_OFFSET + blockSize) + 3) & ~3);
    gSound.vowTable = memory;
    available = gSound.memorySize - ((u32)memory - start);
    FS_InitFile(&file);
    if (!FS_ConvertPathToFileID(&fileId, gSoundArchivePathBuffer)) {
        size = 0;
        gSound.vowTableSize = 0;
        gSound.vowTable = 0;
    } else {
        if (!FS_OpenFileFast(&file, fileId)) {
            return 0;
        }
        if (FS_ReadFile(&file, memory, 4) != 4) {
            return 0;
        }
        size = *(u32 *)gSound.vowTable;
        gSound.vowTableSize = size;
        if (available < (u32)size) {
            return 0;
        }
        if (size != FS_ReadFile(&file, gSound.vowTable, size)) {
            return 0;
        }
        FS_CloseFile(&file);
    }
    end = (char *)(((u32)(memory + size) + 0x1f) & ~0x1f);
    gSound.captureBuffer = 0;
    if (captureSize) {
        gSound.captureBuffer = end;
    }
    memory = end + captureSize;
    pool = NNS_SndHeapCreate(memory, gSound.memorySize - ((u32)end - start) - captureSize);
    if (!pool) {
        return 0;
    }
    if (Sound_InitLoadState(gSoundArchivePath, gSoundArchivePathBuffer) < 0) {
        return 0;
    }
    NNS_SndArcInit(&gSoundArchive, gSoundArchivePath, pool, 0);
    Sound_InitStreaming(priority);
    /* the sound heap keeps what it has used; the rest becomes the other heap */
    end = memory + Heap_TrimUnusedTail(((SndHeap *)pool)->frameHeap);
    end = (char *)(((u32)end + 0x1f) & ~0x1f);
    gSound.heapSize = gSound.memorySize - (end - memoryStart);
    gSound.heap = NNS_FndCreateExpHeapEx(end, gSound.heapSize, 0);
    Heap_SetBestFit(gSound.heap, 1);
    gSound.soundHeap = pool;
    if (gSound.captureBuffer) {
        Snd_StartCaptureThread(priority - 1);
    }
    Sound_ResetState();
    gSound.flags |= SOUND_STATE_RUNNING | SOUND_STATE_ENABLED;
    return 1;
}
