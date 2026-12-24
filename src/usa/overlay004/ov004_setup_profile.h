#ifndef OV004_SETUP_PROFILE_H
#define OV004_SETUP_PROFILE_H

#include "ov004_setup_ui.h"

/* The settings of one connection. */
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
    u8 aossKeys[4][5];      /* the short keys that AOSS hands out */
    u8 reservedE5;
    u8 wepMode : 2;
    u8 wepFormat : 6;
    u8 status;
    u8 reservedE8[7];
    u8 active;              /* one bit per connection in use, in the first two */
} ProfileData;

/* One of the console's three stored connections. */
typedef struct {
    ProfileData data;
    u8 owner[14];
    u16 crc;
} StoredProfile;

/* A connection being set up, with the settings screens' own additions. */
typedef struct {
    ProfileData data;
    u8 subnetMask[4];
    u8 slot;
    u8 autoAddress;
    u8 autoDns;
} WifiProfile;

#define PROFILE_EMPTY 0xff

/* The working copy of the connection being set up. */
extern WifiProfile *Ov004_GetProfile(void);
/* Status of a stored connection. */
extern int Ov004_GetSlotStatus(int index);
/* Loads a stored connection into the working copy. */
extern void Ov004_LoadProfile(int index);
/* Erases a stored connection. */
extern void Ov004_EraseSlot(int index);

#endif
