#ifndef GAME_SAVE_IO_H_
#define GAME_SAVE_IO_H_

#include "scene2d.h"
#include "save_labels.h"
#include "puzzle_path.h"

/* The sequence number increases once per save. Two consecutive slots get the same data. */
typedef struct {
    u32 magic, sequence, length, checksum;
} SaveBlock;
enum { SAVE_SLOTS = 8, SAVE_RECIPES = 50 };
#define SAVE_MAGIC 0x59474454           /* "TDGY" */
#define SAVE_BYTES sizeof(Save)
#define SAVE_ADDRESS(slot) (0x20000 + (slot) * 0x4000)

#define NO_LOCK_ID (-3)                 /* OS_GetLockID has no free one */

/* Save_Read and Save_Write reach the save count through the preceding lastMet word. */
#define SAVE_SEQUENCE SAVE_GLOBALS.file.saveSequence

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

extern void ErrorScreen_HaltOnRead(void);
extern void ErrorScreen_HaltOnWrite(void);
extern void ErrorScreen_Show(int error);
extern int Save_CheckBackup(void);
extern int Save_EraseBlocks(void);
extern int Save_EraseFriends(void);
extern int Save_EraseRecipe(int slot);
extern void Save_FindRecipes(void);
extern void Save_Init(void);
extern int Save_Read(void);
extern int Save_ReadRecipe(int slot, NamedDeck *recipe);
extern void Save_ResetLooks(void);
extern void Save_SetOwnerName(void);
extern void Save_SetStarterDeck(void);
extern int Save_Write(void);
extern int Save_WriteRecipe(int slot, const NamedDeck *recipe);

#endif /* GAME_SAVE_IO_H_ */
