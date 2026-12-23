/* func_02092ba4: read from NDS IPC region — `*(0x27ffdc4 + idx*4)`. */

unsigned int func_02092ba4(unsigned int idx) {
    return *(volatile unsigned int *)(0x027ffdc4 + idx * 4);
}
