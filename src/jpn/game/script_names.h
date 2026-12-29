#ifndef GAME_SCRIPT_NAMES_H_
#define GAME_SCRIPT_NAMES_H_

typedef struct { char *w[3]; } ClerkTable;
typedef struct { char *w[20]; } ScriptTable;
typedef struct { char *a[12]; } ReferenceRoomNames;
typedef struct { char *v[18]; } SpiritNames;

extern const ClerkTable gStoreClerkNames;
extern const ScriptTable gStoreScriptNames;
extern const ReferenceRoomNames gReferenceRoomScriptNames;
extern const SpiritNames gSpiritDuelistNames;

#endif
