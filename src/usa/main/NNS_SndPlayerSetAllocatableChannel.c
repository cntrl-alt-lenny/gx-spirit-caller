extern char gSndPlayers_AllocatableChannels[];

void NNS_SndPlayerSetAllocatableChannel(int idx, int arg) {
    *(int *)(gSndPlayers_AllocatableChannels + idx * 0x24) = arg;
}
