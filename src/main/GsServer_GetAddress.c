/* The network address of a server, the first member of its record. */

int GsServer_GetAddress(void *p) {
    return *(int *)p;
}
