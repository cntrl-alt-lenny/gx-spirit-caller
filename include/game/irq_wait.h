#ifndef GAME_IRQ_WAIT_H_
#define GAME_IRQ_WAIT_H_

#include <nitro/os_thread_queue.h>

extern OSThreadQueue OSi_IrqCheckBuf;    /* threads waiting for an interrupt */

#endif /* GAME_IRQ_WAIT_H_ */
