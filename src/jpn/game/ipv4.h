#ifndef GAME_IPV4_H_
#define GAME_IPV4_H_

typedef struct {
    int addr;
} InAddr;

extern char *SOC_InetNtoA(InAddr address);
extern InAddr gGsReport_Ipv4Addresses[5];

#endif
