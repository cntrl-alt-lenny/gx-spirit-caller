/* Wifi_Free: minimal pass-through thunk to Memory_FreeBlock. */

extern void Memory_FreeBlock(void *block);

void Wifi_Free(void *p) {
    Memory_FreeBlock(p);
}
