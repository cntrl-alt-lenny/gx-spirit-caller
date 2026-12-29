/* WM_StepDataSharing: gives this console's data to the others and copies the next set to `set`; the
 * one or two that WM_StartDataSharing begins with hold no data. WM_ERRCODE_NO_DATASET when there is
 * none yet. */
#include "../game/wm_operations.h"
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/wm.h>
#include <nitro/wm_state.h>

typedef unsigned short u16;

int WM_StepDataSharing(WmDataSharing *sharing, void *ownData, WmSharedSet *set) {
    int result = WMi_CheckStateEx(2, WM_STATE_PARENT_MP, WM_STATE_CHILD_MP);
    int aidOrResult, ready, isMyTurn, onlyParentMissing;
    u16 slot;

    if (result != 0) {
        return result;
    }
    if (sharing == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (ownData == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (set == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    aidOrResult = WM_GetAID();
    if (aidOrResult == 0) {
        ready = WMi_GetMPReadyAIDs();
    }
    if (sharing->status == WM_SHARING_FAILED) {
        return WM_ERRCODE_FAILED;
    }
    if (sharing->status != WM_SHARING_RUNNING && sharing->status != WM_SHARING_SEND_AGAIN) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    result = WM_ERRCODE_NO_DATASET;
    if (aidOrResult == 0) {
        isMyTurn = 0;
        onlyParentMissing = 0;
        if (sharing->status == WM_SHARING_SEND_AGAIN) {
            sharing->status = WM_SHARING_RUNNING;
            slot = (sharing->fillIndex + 3) & 3; /* the one before */
            aidOrResult = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, sharing,
                &sharing->sets[slot], sharing->setSize, (u16)(sharing->aids & ready),
                sharing->port, 1);
            if (aidOrResult == WM_ERRCODE_NO_CHILD) {
                sharing->sequences[slot] = WM_NO_SEQUENCE;
                sharing->sentIndex = WM_NEXT_SHARED_SET(sharing->sentIndex);
            } else if (aidOrResult != WM_ERRCODE_SUCCESS && aidOrResult != WM_ERRCODE_OPERATING) {
                sharing->status = result; /* 5 is WM_SHARING_FAILED too */
                return WM_ERRCODE_FAILED;
            }
        }
        if (sharing->readIndex != sharing->sentIndex) {
            sharing->sets[sharing->readIndex].aids |= 1;
            MIi_CpuCopy16(&sharing->sets[sharing->readIndex], set, sizeof(WmSharedSet));
            isMyTurn = 1;
            result = WM_ERRCODE_SUCCESS;
            sharing->readSequence = sharing->sequences[sharing->readIndex];
            sharing->readIndex = WM_NEXT_SHARED_SET(sharing->readIndex);
            if (sharing->isDouble == 0 && ready != 0 &&
                sharing->sets[sharing->fillIndex].aids == 1) {
                onlyParentMissing = isMyTurn;
            } else {
                onlyParentMissing = 0;
            }
        }
        WmDataSharingSendDataSet(sharing, 0);
        if (isMyTurn != 0) {
            WmDataSharingReceiveData(sharing, 0, ownData);
            if (sharing->isDouble == 0) {
                WmDataSharingSendDataSet(sharing, onlyParentMissing);
            }
        }
    } else {
        isMyTurn = 0;
        if (sharing->status == WM_SHARING_SEND_AGAIN) {
            sharing->status = WM_SHARING_RUNNING;
            isMyTurn = 1;
        } else if (sharing->readIndex != sharing->fillIndex) {
            /* a set without the parent's bit is handed out one call later */
            if (!(sharing->sets[sharing->readIndex].aids & 1)) {
                sharing->sets[sharing->readIndex].aids |= 1;
            } else {
                MIi_CpuCopy16(&sharing->sets[sharing->readIndex], set, sizeof(WmSharedSet));
                isMyTurn = 1;
                result = WM_ERRCODE_SUCCESS;
                sharing->readSequence = sharing->sequences[sharing->readIndex];
                sharing->readIndex = WM_NEXT_SHARED_SET(sharing->readIndex);
            }
        }
        if (isMyTurn != 0) {
            char *copy = (char *)&sharing->sets[sharing->sentIndex] + 0x20;

            MIi_CpuCopy16(ownData, copy, sharing->stride);
            aidOrResult = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, sharing, copy,
                sharing->stride, sharing->aids, sharing->port, 1);
            sharing->sentIndex = WM_NEXT_SHARED_SET(sharing->sentIndex);
            if (aidOrResult != WM_ERRCODE_OPERATING && aidOrResult != WM_ERRCODE_SUCCESS) {
                sharing->status = WM_SHARING_FAILED;
                result = WM_ERRCODE_FAILED;
            }
        }
    }
    return result;
}
