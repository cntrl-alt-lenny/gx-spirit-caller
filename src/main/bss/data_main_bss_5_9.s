; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 61 .bss symbols, range 0x0219dc74..0x0219ed20.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 2 of 6, cm-bss-convert-3).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-8).

        .bss

        .global gDwcLoginCallbackArg
gDwcLoginCallbackArg:
        .space 0x4
        .global gDwcLogin
gDwcLogin:
        .space 0x4
        .global gDwcLoginAuthCallback
gDwcLoginAuthCallback:
        .space 0x4
        .global gDwcFriends
gDwcFriends:
        .space 0x4
        .global gDwcMatchTimer
gDwcMatchTimer:
        .space 0x4
        .global gDwcMatchWork
gDwcMatchWork:
        .space 0x4
        .global gDwcMatchOnce
gDwcMatchOnce:
        .space 0x4
        .global gDwcMatchExtraFilter
gDwcMatchExtraFilter:
        .space 0x4
        .global gDwcMatchAidList
gDwcMatchAidList:
        .space 0x20
        .global gDwcMatchKeys
gDwcMatchKeys:
        .space 0x1
        .global gDwcMatchKeys_IsText
gDwcMatchKeys_IsText:
        .space 0x1
        .global data_0219dcb6
data_0219dcb6:
        .space 0x2
        .global gDwcMatchKeys_Name
gDwcMatchKeys_Name:
        .space 0x4
        .global gDwcMatchKeys_Value
gDwcMatchKeys_Value:
        .space 0x730
        .global gDwcDataWork
gDwcDataWork:
        .space 0x4
        .global gGsServiceStatus
gGsServiceStatus:
        .space 0x4
        .global gGsAvailabilityHostOverride
gGsAvailabilityHostOverride:
        .space 0x40
        .global gGsGameName
gGsGameName:
        .space 0x40
        .global gGsAvailabilityCheck
gGsAvailabilityCheck:
        .space 0x4
        .global gGsAvailabilityServerAddress
gGsAvailabilityServerAddress:
        .space 0x4
        .global gGsAvailabilityAddress_Ip
gGsAvailabilityAddress_Ip:
        .space 0x4
        .global gGsAvailability_QueryPacket
gGsAvailability_QueryPacket:
        .space 0x5
        .global gGsAvailabilityQuery_GameName
gGsAvailabilityQuery_GameName:
        .space 0x47
        .global gGsLocalHostAliases
gGsLocalHostAliases:
        .space 0x4
        .global gGsLastSocketError
gGsLastSocketError:
        .space 0x4
        .global gGsLocalHost
gGsLocalHost:
        .space 0x10
        .global gGsLocalHostAddress
gGsLocalHostAddress:
        .space 0x14
        .global gGsLocalHostAddressList
gGsLocalHostAddressList:
        .space 0x18
        .global gGsDataReceivedLength
gGsDataReceivedLength:
        .space 0x4
        .global gGsDataReceiveBuffer
gGsDataReceiveBuffer:
        .space 0x4
        .global gGsDataRequests
gGsDataRequests:
        .space 0x4
        .global data_0219e51c
data_0219e51c:
        .space 0x4
        .global gGsDataReplyBufferIndex
gGsDataReplyBufferIndex:
        .space 0x4
        .global gGsDataReceiveCapacity
gGsDataReceiveCapacity:
        .space 0x4
        .global gDwcGameName
gDwcGameName:
        .space 0x100
        .global gDwcSecretKey
gDwcSecretKey:
        .space 0x100
        .global gGsDataReplyFieldBuffers
gGsDataReplyFieldBuffers:
        .space 0x200
        .global gGt2EndpointBufferIndex
gGt2EndpointBufferIndex:
        .space 0x4
        .global gGt2EndpointTextBuffers
gGt2EndpointTextBuffers:
        .space 0x2c
        .global gGsNatSecondServerHostName
gGsNatSecondServerHostName:
        .space 0x4
        .global gGsNatFirstServerHostOverride
gGsNatFirstServerHostOverride:
        .space 0x4
        .global gGsNatServer2Address
gGsNatServer2Address:
        .space 0x4
        .global gGsNatServer1Address
gGsNatServer1Address:
        .space 0x4
        .global gGsNatNegotiations
gGsNatNegotiations:
        .space 0x4
        .global gGsNatReceiveBuffer
gGsNatReceiveBuffer:
        .space 0x200
        .global gGsReportLocalIpCount
gGsReportLocalIpCount:
        .space 0x4
        .global gGsReport_Ipv4Addresses
gGsReport_Ipv4Addresses:
        .space 0x14
        .global gGsReportHostName
gGsReportHostName:
        .space 0x40
        .global gGsReportReceiveBuffer
gGsReportReceiveBuffer:
        .space 0x100
        .global gGsServerTokenPosition
gGsServerTokenPosition:
        .space 0x4
        .global gGsServer_StringTable
gGsServer_StringTable:
        .space 0x4
        .global gGsNoServer
gGsNoServer:
        .space 0x4
        .global gGsListServerHostOverride
gGsListServerHostOverride:
        .space 0x4
        .global gGsServerListBeingSorted
gGsServerListBeingSorted:
        .space 0x4
        .global gSoclConfig
gSoclConfig:
        .space 0x4
        .global data_0219ecdc
data_0219ecdc:
        .space 0x4
        .global gSoclSavedIpAddress
gSoclSavedIpAddress:
        .space 0x4
        .global gSOCLi_DhcpState
gSOCLi_DhcpState:
        .space 0x4
        .global gSoclStartupSocket
gSoclStartupSocket:
        .space 0x4
        .global gSOCLi_CpsSettings
gSOCLi_CpsSettings:
        .space 0x30
        .global gSoclCommandPacketBuffer
gSoclCommandPacketBuffer:
        .space 0x4
