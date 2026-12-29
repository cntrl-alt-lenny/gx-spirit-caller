#include "../../game/digest_state.h"

extern void Dgt_ProcessHash2Blocks(Sha1Ctx *, const unsigned char *, unsigned int);

void (*gDgtHash2BlockFunc)(Sha1Ctx *, const unsigned char *, unsigned int) = Dgt_ProcessHash2Blocks;
