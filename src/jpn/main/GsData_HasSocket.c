/* GsData_HasSocket: returns (gGsDataSocket != -1) as a 0/1 bool. */

extern int gGsDataSocket;

int GsData_HasSocket(void) {
    return gGsDataSocket != -1;
}
