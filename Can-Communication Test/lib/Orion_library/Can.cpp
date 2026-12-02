#include "Can.h"
#include "Arduino.h"

FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> Can1;

void send_cb(uint32_t arbitration_id, uint8_t *data, uint8_t data_size, bool rtr)
{
  CAN_message_t tx;
  tx.id = arbitration_id;
  tx.len = data_size;
  tx.flags.extended = 1;
  tx.flags.remote   = rtr;
  for (uint8_t i = 0; i < data_size && i < 8; i++) tx.buf[i] = data[i];
  Can1.write(tx);
}

bool recv_cb(uint32_t *arbitration_id, uint8_t *data, uint8_t *data_size)
{
  CAN_message_t rx;
  if (Can1.read(rx)) {
    *arbitration_id = rx.id;
    *data_size = rx.len;
    for (uint8_t i = 0; i < rx.len && i < 8; i++) data[i] = rx.buf[i];
    return true;
  }
  return false;
}

void delay_us_cb(uint32_t us) { delayMicroseconds(us); }