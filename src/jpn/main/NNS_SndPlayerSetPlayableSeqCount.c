/* NNS_SndPlayerSetPlayableSeqCount: indexed 32-bit store of zero-extended u16.
 *
 * Variant of NNS_SndPlayerSetAllocatableChannel: same stride-0x24 indexed
 * 32-bit store, but the value is widened from u16 (so mwcc emits
 * `lsl 16; lsr 16` to zero-extend before the `str`).
 */

extern char data_021a4bec[];

void NNS_SndPlayerSetPlayableSeqCount(int idx, int v) {
    *(int *)(data_021a4bec + idx * 0x24) = (unsigned short)v;
}
