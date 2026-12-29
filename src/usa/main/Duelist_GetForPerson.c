/* A person can have different duelist numbers at different points in the story. */
#include "../game/deck.h"
#include "../game/scene2d.h"

extern const unsigned char gPersonDuelists[88];

int Duelist_GetForPerson(int person) {
    int duelist = gPersonDuelists[person];
    int chapter = gSave.system.chapter;
    int part = gSave.system.part;

    switch (duelist) {
    case 2:
        if (chapter >= 0x24) {
            return 0x4a;
        }
        return duelist;
    case 3:
        if (chapter >= 0x29) {
            return 0x5e;
        }
        return duelist;
    case 5:
        if (chapter >= 0x18) {
            duelist = 0x4b;
        }
        if (chapter >= 0x17 && part >= 0x4) {
            duelist = 0x4b;
        }
        return duelist;
    case 7:
        if (chapter >= 0x2c) {
            duelist = 0x3f;
        }
        if (chapter >= 0x2b && part >= 0x3) {
            duelist = 0x3f;
        }
        return duelist;
    case 0x49:
        if (chapter < 0xa) {
            duelist = 0x2d;
        }
        if (chapter != 0xa) {
            return duelist;
        }
        if (part < 0x7) {
            duelist = 0x2d;
        }
        return duelist;
    case 0x3b:
        if (chapter == 0x21 && part == 3) {
            duelist = 0x3c;
        }
        if (chapter == 0x21 && part == 4) {
            duelist = 0x3d;
        }
        return duelist;
    default:
        return duelist;
    }
}
