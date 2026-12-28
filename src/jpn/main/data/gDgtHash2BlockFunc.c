/* Code-pointer slot.
 *
 * gDgtHash2BlockFunc holds a 4-byte pointer to Dgt_ProcessHash2Blocks (an arm- mode function).
 */

extern char Dgt_ProcessHash2Blocks;

void *gDgtHash2BlockFunc = &Dgt_ProcessHash2Blocks;
