#ifndef TELEMETRY_PARSER_H
#define TELEMETRY_PARSER_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define FRAME_START_BYTE 0xAA

typedef struct __attribute__((packed)) {
    uint8_t  start_byte;
    uint16_t msg_id;
    uint8_t  payload_len;
    uint8_t  payload[8];
    uint16_t checksum;
} TelemetryFrame_t;

uint16_t Calculate_Checksum(const uint8_t *data, uint8_t len);
bool Parse_Telemetry_Frame(const uint8_t *raw_stream, size_t len, TelemetryFrame_t *frame);
uint16_t Endian_Swap16(uint16_t val);
#endif
