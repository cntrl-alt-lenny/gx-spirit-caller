#ifndef GAME_CPS_RECEIVE_H_
#define GAME_CPS_RECEIVE_H_

/* The receiver and the packet callback share this ring. */
extern void *volatile gCpsReceiveWaitThread;
extern unsigned char *gCPS_ReceiveBuffer;
extern volatile unsigned int gCpsReceiveBufferSize;
extern volatile unsigned int gCpsReceiveWriteOffset;
extern volatile unsigned int gCpsReceiveReadOffset;

#endif
