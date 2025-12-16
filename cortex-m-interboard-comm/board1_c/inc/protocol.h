#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "protocol_common.h"
#include <stdbool.h>

// Protocol layer functions
void Protocol_Init(void);
bool Protocol_SendPacket(Packet* packet);
bool Protocol_ReceivePacket(Packet* packet, uint32_t timeout_ms);
void Protocol_Process(void);

// High-level API
bool Protocol_SendLEDControl(const LEDControlData* led_data);
bool Protocol_SendSensorRequest(const SensorRequestData* sensor_req);
bool Protocol_SendConfigUpdate(const ConfigData* config);
bool Protocol_SendSystemStatus(const SystemStatusData* status);
bool Protocol_SendErrorResponse(ErrorCode error, uint8_t command_related, const char* message);

// Callback function type for received packets
typedef void (*PacketReceivedCallback)(Packet* packet);
void Protocol_RegisterCallback(PacketReceivedCallback callback);

// Statistics
typedef struct {
    uint32_t packets_sent;
    uint32_t packets_received;
    uint32_t errors_detected;
    uint32_t retransmissions;
} ProtocolStats;

ProtocolStats* Protocol_GetStats(void);

#endif // PROTOCOL_H
