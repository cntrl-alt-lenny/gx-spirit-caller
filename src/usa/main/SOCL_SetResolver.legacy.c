typedef struct {
    int a;
    int b;
} pair_0206e1e8_t;

extern pair_0206e1e8_t gDnsServers;
extern unsigned int SOCL_GetHostID(void);

int SOCL_SetResolver(int a, int b) {
    if (SOCL_GetHostID() == 0) {
        return -0x27;
    }
    gDnsServers.a = a;
    gDnsServers.b = b;
    return 0;
}
