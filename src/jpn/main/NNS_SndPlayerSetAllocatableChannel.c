/* NNS_SndPlayerSetAllocatableChannel: indexed store data[idx*0x24] = arg.
 *
 * mwcc emits `mov` + `mul` here rather than `mla` because the only
 * accumulator slot is consumed by the address load — see func_020522f8
 * for the `mla` variant when base is loaded earlier.
 */

extern char data_021a4bf0[];

void NNS_SndPlayerSetAllocatableChannel(int idx, int arg) {
    *(int *)(data_021a4bf0 + idx * 0x24) = arg;
}
