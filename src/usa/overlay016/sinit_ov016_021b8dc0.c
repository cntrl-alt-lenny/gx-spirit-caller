#include "../game/ov016_core.h"
/* Constructs gOv016_FriendInfo when the overlay is loaded and registers its destructor.
 * src/usa/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov016_ConstructFriendInfo(void *obj);
extern void Ov016_DestructFriendInfo(void *obj);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8dc0(void) {
    Ov016_ConstructFriendInfo(&gOv016_FriendInfo);
    __register_global_object(&gOv016_FriendInfo, Ov016_DestructFriendInfo,
        &gOv016_FriendInfoDestructor.destructor);
}

#pragma section INIT end
