#ifndef GAME_SAVE_IO_H_
#define GAME_SAVE_IO_H_

#include "scene2d.h"

/* Save_CheckBackup defines the first four words separately, followed by the save.
 * The sequence number increases once per save. Two consecutive slots get the same data. */
typedef struct {
    int sleepDisabled, error, damaged, slot;
    Save data;
} SaveState;
extern SaveState gSaveState;

typedef struct {
    u32 magic, sequence, length, checksum;
} SaveBlock;
enum { SAVE_SLOTS = 8, SAVE_RECIPES = 50 };
#define SAVE_MAGIC 0x59474454
#define SAVE_BYTES 0x1b0c
#define SAVE_ADDRESS(slot) (0x20000 + (slot) * 0x4000)

/* Save_Read and Save_Write load the counter relative to the lastMet word.
 * The following two words belong to gPuzzleTreeFile. */
typedef struct {
    const char *path;
    u32 saveCount;
} PuzzleTreePath;
extern PuzzleTreePath gPuzzleTreeFile;
typedef struct {
    u32 lastMet;
    PuzzleTreePath puzzle;
    const char *tutorial;
} SaveGlobals;
/* This view spans three adjacent symbols, starting with the four-byte lastMet
 * scalar. An unsized array keeps the original base load in both save routines. */
extern SaveGlobals data_020c3f48[];
#define SAVE_GLOBALS data_020c3f48[0]
#define SAVE_SEQUENCE SAVE_GLOBALS.puzzle.saveCount

extern int Save_GetConsoleLanguage(void);
extern int Save_Exists(void);
extern int Save_HasError(void);
extern int Save_WasDamaged(void);
extern void Save_ResetData(void);
extern int Save_DeleteAll(void);
extern u32 Save_GetChecksum(const void *data, u32 length);
extern int CARD_IsEnabled(void);
extern void Cartridge_LockBackup(int lock_id); /* acquire the card before a transfer */
extern void Cartridge_UnlockBackup(int lock_id); /* release it afterwards */
extern int CARDi_RequestStreamCommand(unsigned int src, unsigned int dst, unsigned int length,
    void (*callback)(void *), void *arg, int async, int type, int retry, int mode);

#define FRIEND_MAGIC 0x59474652
#define FRIEND_ADDRESS 0x8000
#define FRIEND_BYTES 0x13b0
#define RECIPE_MAGIC 0x59475243
#define RECIPE_ADDRESS(slot) (0x10000 + (slot) * 0x200)

static inline int readSaveData(u32 address, void *data, u32 length) {
    return CARDi_RequestStreamCommand(address, (u32)data, length, 0, 0, 0, 6, 1, 0);
}

static inline int writeSaveData(u32 address, const void *data, u32 length) {
    return CARDi_RequestStreamCommand((u32)data, address, length, 0, 0, 0, 7, 10, 2);
}

#endif /* GAME_SAVE_IO_H_ */
