/* func_02033568: write 3 ints to fields at offsets 0xe84/0xe88/0xe8c. */
void func_02033568(void *p, int a, int b, int c) {
    *(int *)((char *)p + 0xe84) = a;
    *(int *)((char *)p + 0xe88) = b;
    *(int *)((char *)p + 0xe8c) = c;
}
