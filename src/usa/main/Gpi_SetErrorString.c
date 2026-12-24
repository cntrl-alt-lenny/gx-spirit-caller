/* Gpi_SetErrorString: tail-call into Gpi_CopyString(*p, b, 0x100). */

extern void Gpi_CopyString(char *dst, char *src, int n);

void Gpi_SetErrorString(void *p, char *msg) {
    Gpi_CopyString(*(char **)p, msg, 0x100);
}
