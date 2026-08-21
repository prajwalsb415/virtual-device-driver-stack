#include <stdio.h>
#include "driver_regs.h"
#include "telemetry_parser.h"

int main() {
    printf("[System] Initializing Virtual Driver & Memory Buffers...\n");
    UART_Init(115200);

    // 14-byte frame: Start(0xAA), MsgID(0x0100), Len(4), Payload(8 bytes), Checksum(0x00E6)
    uint8_t simulated_packet[] = {
        0xAA,                                           // Byte 0: Start Byte
        0x00, 0x01,                                     // Bytes 1-2: Msg ID (0x0100)
        0x04,                                           // Byte 3: Payload Length
        0x1E, 0x00, 0x64, 0x64, 0x00, 0x00, 0x00, 0x00, // Bytes 4-11: 8-byte Payload (0x1E = 30°C)
        0xE6, 0x00                                      // Bytes 12-13: 16-bit Checksum (0x00E6 in little-endian)
    };

    printf("[Hardware] Simulating external UART frame reception...\n");
    for (size_t i = 0; i < sizeof(simulated_packet); i++) {
        UART_Simulate_Hardware_Byte_Rx(simulated_packet[i]);
    }

    uint8_t rx_buffer[32];
    size_t count = 0;
    uint8_t byte;

    while (UART_Read_Byte(&byte) == 0) {
        rx_buffer[count++] = byte;
    }

    printf("[Driver] Pulled %zu bytes from ISR FIFO.\n", count);

    TelemetryFrame_t frame;
    if (Parse_Telemetry_Frame(rx_buffer, count, &frame)) {
        printf("[App] Frame Valid! Msg ID: 0x%04X, Payload Size: %d bytes\n", 
               frame.msg_id, frame.payload_len);
        printf("[App] Engine Temp: %d deg C\n", frame.payload[0]);
    } else {
        printf("[Error] Frame validation or checksum failed.\n");
    }

    return 0;
}
