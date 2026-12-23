/* data_021020b4: the padding for the last block of a hash: 0x80, then zeros. func_02078498 reads 1 to 64 bytes
 * from its start; func_0207845c reads 44 zeros from its second byte. */
unsigned char data_021020b4[64] = { 0x80 };
