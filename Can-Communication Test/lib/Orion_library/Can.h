#ifndef Can.h
#define Can.h

#include "Arduino.h"
#include "FlexCAN_T4.h"

extern FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> Can1;

void send_cb(uint32_t arbitration_id, uint8_t *data, uint8_t data_size, bool rtr);

bool recv_cb(uint32_t *arbitration_id, uint8_t *data, uint8_t *data_size);

void delay_us_cb(uint32_t us);

#endif