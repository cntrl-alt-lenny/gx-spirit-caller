/* Data-pointer slot pointing at an already-claimed typed array.
 *
 * data_02101500 holds a 4-byte pointer to data_02101504, which is already claimed in
 * src/main/data_02101504.c as an `unsigned char[272]`.
 */

extern char data_02101504;

void *data_02101500 = &data_02101504;
