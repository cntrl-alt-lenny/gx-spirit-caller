#ifndef GAME_GS_KEY_NAMES_H_
#define GAME_GS_KEY_NAMES_H_

/* The writer accepts 0xfe, which falls on the adjacent gGsQueryFinalTag label. */
extern char *gGsKeyNames[];
extern void GsReport_RegisterKeyName(int id, char *name);

#endif
