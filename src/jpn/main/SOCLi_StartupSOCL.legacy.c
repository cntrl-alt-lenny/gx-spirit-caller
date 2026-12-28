/* The start of the library's settings, which SOCL_Startup is given. */
typedef struct {
    char pad00[0x20];
    int commandPacketCount;     /* 0x20 */
} SoclConfig;

extern SoclConfig *gSoclConfig;
extern void *gSoclStartupSocket;             /* what SOCL_CreateSocket returned: a
                                             * socket, or -49 */
extern struct SocketSettings gSoclStartupSocketConfig;            /* the settings of that socket */
extern int SOCLi_StartupCommandPacketQueue(int count);
struct SocketSettings;
extern int SOCL_CreateSocket(struct SocketSettings *settings);

/* Makes the command packets, then tries to make a first socket. Returns what making the packets
 * returns, also when there is no socket. */
int SOCLi_StartupSOCL(void) {
    int result = SOCLi_StartupCommandPacketQueue(gSoclConfig->commandPacketCount);

    if (result >= 0) {
        gSoclStartupSocket = (void *)SOCL_CreateSocket(&gSoclStartupSocketConfig);
    }
    return result;
}
