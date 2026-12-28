/* Gpi_EnlargeSocketBuffers: straight-line sequence of toggle calls on arg0.
 *   Gs_SetReceiveBufferSize(p, 0x4000); ...0x8000;0x10000;0x20000;0x40000
 *   Gs_SetSendBufferSize(p, 0x4000); ...0x8000;0x10000
 *   func_020550fc(p); func_020550b4(p)
 */

extern int func_020550b4(int socket);
extern int func_020550fc(int socket);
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
    func_020550fc(p);
    func_020550b4(p);
}
