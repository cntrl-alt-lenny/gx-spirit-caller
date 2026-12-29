#ifndef GAME_DWC_STATUS_H_
#define GAME_DWC_STATUS_H_

/* Allocate session memory and query connection status, errors and player identifiers. */

extern void *Dwc_AllocMemory(int allocationKind, int size, int alignment);
extern void *Dwc_AllocateMemory(int allocationKind, int size);
extern int Dwc_CheckGpResult(int code);
extern void Dwc_ClearError(void);
extern void Dwc_FreeMemory(int allocationKind, void *memory, int size);
extern unsigned char Dwc_GetConnectionPlayerId(void *connection);
extern unsigned char Dwc_GetConnectionSlotIndex(void *connection);
extern int Dwc_GetErrorDetails(int *out0, int *out1);
extern int Dwc_GetLocalPlayerId(void);
extern int Dwc_GetPlayerCount(void);
extern int Dwc_GetPlayerList(unsigned char **playerIds);
extern int Dwc_GetPlayerMask(void);
extern int Dwc_GetSessionState(void);
extern int Dwc_HasError(void);
extern int Dwc_InitLibrary(void *self);
extern int Dwc_MakePlayerMask(unsigned char *arr, int count);
extern void Dwc_OnLoginDone(int error, int profileId, int unused);
extern void *Dwc_ResizeAlignedBlock(int allocationKind, void *p, int oldSize, int newSize,
    int align);
extern void *Dwc_ResizeBlock(int allocationKind, void *p, int oldSize, int newSize);
extern void Dwc_SelectAuthServer(int sel);
extern void Dwc_SetError(int error, int detail);

void DwcMatch_Fail(int kind, int detail);

extern int Dwc_UpdateConnectionStatus(void);

#endif /* GAME_DWC_STATUS_H_ */
