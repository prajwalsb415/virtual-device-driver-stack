#include "telemetry_parser.h"

uint16_t Calculate_Checksum(const uint8_t *data, uint8_t len) {
    uint16_t sum = 0;
    for (uint8_t i = 0; i < len; i++) sum += data[i];
    return sum;
}

uint16_t Endian_Swap16(uint16_t val) {
    return (uint16_t)((val << 8) | (val >> 8));
}

bool Parse_Telemetry_Frame(const uint8_t *raw_stream, size_t len, TelemetryFrame_t *frame) {
    if (len < sizeof(TelemetryFrame_t) || raw_stream[0] != FRAME_START_BYTE) return false;
    const TelemetryFrame_t *src = (const TelemetryFrame_t *)raw_stream;
    if (Calculate_Checksum(src->payload, src->payload_len) != src->checksum) return false;
    *frame = *src;
    return true;
}
