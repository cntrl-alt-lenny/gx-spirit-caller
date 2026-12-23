/* NNSi_SndPlayerFreeSeqPlayer: minimal pass-through thunk to ShutdownPlayer. */

extern void ShutdownPlayer(void *p);

void NNSi_SndPlayerFreeSeqPlayer(void *p) {
    ShutdownPlayer(p);
}
