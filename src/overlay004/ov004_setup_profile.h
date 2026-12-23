#ifndef OV004_SETUP_PROFILE_H
#define OV004_SETUP_PROFILE_H

#include "ov004_setup_ui.h"

/* One of the console's three stored connections. */
typedef struct {
    u8 reserved00[0x40];
    u8 ssid[0x20];
    u8 reserved60[0x20];
    u8 wepKeys[4][16];
    u8 address[4];
    u8 gateway[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 subnetBits;
    u8 reservedD1[0x15];
    u8 wepMode : 2;
    u8 wepFormat : 6;
    u8 status;
    u8 reservedE8[7];
    u8 active;
    u8 owner[14];
    u16 crc;
} StoredProfile;

/* A connection being set up, with the settings screens' own additions. */
typedef struct {
    u8 reserved00[0x40];
    u8 ssid[0x20];
    u8 reserved60[0x20];
    u8 wepKeys[4][16];
    u8 address[4];
    u8 gateway[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 subnetBits;
    u8 reservedD1[0x15];
    u8 wepMode : 2;
    u8 wepFormat : 6;
    u8 status;
    u8 reservedE8[8];
    u8 subnetMask[4];
    u8 slot;
    u8 autoAddress;
    u8 autoDns;
} WifiProfile;

#define PROFILE_EMPTY 0xff

/* The working copy of the connection being set up. */
extern WifiProfile *func_ov004_021f8b00(void);
/* Status of a stored connection. */
extern int func_ov004_021f86a8(int slot);
/* Loads a stored connection into the working copy. */
extern void func_ov004_021f85c0(int slot);
/* Erases a stored connection. */
extern void func_ov004_021f8254(int slot);

#endif
