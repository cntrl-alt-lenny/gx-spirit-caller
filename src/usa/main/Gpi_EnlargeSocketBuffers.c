/* Gpi_EnlargeSocketBuffers: straight-line sequence of toggle calls on arg0.
 *   Gs_SetReceiveBufferSize(p, 0x4000); ...0x8000;0x10000;0x20000;0x40000
 *   Gs_SetSendBufferSize(p, 0x4000); ...0x8000;0x10000
 *   Gs_GetReceiveBufferSize(p); Gs_GetSendBufferSize(p)
 */

extern int Gs_GetSendBufferSize(int socket);
extern int Gs_GetReceiveBufferSize(int socket);
extern int Gs_SetSendBufferSize(int sock, int size);
extern int Gs_SetReceiveBufferSize(int sock, int size);

void Gpi_EnlargeSocketBuffers(int p) {
    Gs_SetReceiveBufferSize(p, 0x4000);
    Gs_SetReceiveBufferSize(p, 0x8000);
    Gs_SetReceiveBufferSize(p, 0x10000);
    Gs_SetReceiveBufferSize(p, 0x20000);
    Gs_SetReceiveBufferSize(p, 0x40000);
    Gs_SetSendBufferSize(p, 0x4000);
    Gs_SetSendBufferSize(p, 0x8000);
    Gs_SetSendBufferSize(p, 0x10000);
    Gs_GetReceiveBufferSize(p);
    Gs_GetSendBufferSize(p);
}
