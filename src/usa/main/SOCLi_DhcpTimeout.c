/* SOCLi_DhcpTimeout: set bit 1 on the int at data_0219ec04.
 *
 * Same shape as ov015_021b3e68 (offset = 0); see its file for the
 * struct-typedef trick that pins base+offset codegen.
 */

extern unsigned int data_0219ec04;

void SOCLi_DhcpTimeout(void) {
    data_0219ec04 |= 0x2;
}
