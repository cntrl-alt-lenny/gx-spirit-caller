#include <nitro/types.h>

/* This console's network address, in the copy of its settings in main memory. */
#define OWN_MAC_ADDRESS ((const u8 *)0x027ffcf4)
#define MAC_ADDRESS_SIZE 6

extern void func_02094688(const void *src, void *dst, u32 size); /* copies bytes */

/* Copies this console's network address to dst. */
void OS_GetMacAddress(u8 *dst) {
    func_02094688(OWN_MAC_ADDRESS, dst, MAC_ADDRESS_SIZE);
}
