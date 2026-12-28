extern char gNNSi_SndPlayers_PlayableSeqCount[];

void NNS_SndPlayerSetPlayableSeqCount(int idx, int v) {
    *(int *)(gNNSi_SndPlayers_PlayableSeqCount + idx * 0x24) = (unsigned short)v;
}
