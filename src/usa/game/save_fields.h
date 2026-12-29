#ifndef GAME_SAVE_FIELDS_H_
#define GAME_SAVE_FIELDS_H_

/* The label inside sceneStack is only an address base. Direct level stores shift it
 * by 16 bytes, and computing it from gSave changes the store order. */
extern unsigned short data_0210585c[0x35];

#endif /* GAME_SAVE_FIELDS_H_ */
