#ifndef GAME_STACK_LAYOUT_H_
#define GAME_STACK_LAYOUT_H_

#include "../game/irq_callback.h"

/* The stacks at the end of the 16 kB of DTCM, as Entry sets them up. From the top: the last 0x40
 * bytes, the supervisor stack (0x40 bytes), the interrupt stack and the stack of the main
 * thread. */

/* The addresses of these two are the sizes in bytes: tools/patch_lcf_arm9_align.py gives them their
 * values, 0 and 0x400, in the link script. The names are ours. Use them only through the macros. */
extern unsigned char GAME_MAIN_STACK_SIZE[];
extern unsigned char GAME_IRQ_STACK_SIZE[];

/* 0: the stack gets all that is left. Below 0: all but that many bytes. */
#define MAIN_STACK_SIZE ((int)GAME_MAIN_STACK_SIZE)
#define IRQ_STACK_SIZE ((unsigned int)GAME_IRQ_STACK_SIZE)

#define IRQ_STACK_END 0x3f80 /* from the start of DTCM */
#define IRQ_STACK_TOP ((unsigned int)gDtcmStart + IRQ_STACK_END)
#define MAIN_STACK_TOP (IRQ_STACK_TOP - IRQ_STACK_SIZE)

/* The first free address in DTCM, after the game's own data there. */
#define DTCM_FREE_START 0x027e0620

/* Written at both ends of a stack, to notice when it runs over. */
#define STACK_TOP_MARKER 0xfddb597d
#define STACK_BOTTOM_MARKER 0x7bf9dd5b

#endif /* GAME_STACK_LAYOUT_H_ */
