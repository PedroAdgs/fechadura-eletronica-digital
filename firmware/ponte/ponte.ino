#include <Arduino.h>
#include <SoftwareSerial.h>
#include <avr/wdt.h>

constexpr uint8_t ID_PINS[] = {8, 9, 10, 11};
constexpr uint8_t CONF_PINS[] = {A0, A1, A2, A3};
constexpr uint8_t ID_SER_PIN = 6;
constexpr uint8_t ID_CLOCK_PIN = 7;
constexpr uint8_t ID_LATCH_PIN = 12;
constexpr uint8_t ID_SHIFT_PINS[] = {ID_SER_PIN, ID_CLOCK_PIN, ID_LATCH_PIN};
constexpr uint8_t ID_OE_N_PIN = A4;
constexpr uint16_t MAX_USERS = 4095;
constexpr uint8_t PAR_PIN = 4;
constexpr uint8_t VALID_PIN = 5;
constexpr uint8_t FAULT_LED = LED_BUILTIN;
constexpr uint32_t ACK_TIMEOUT_MS = 2500;
constexpr uint32_t VALID_MS = 3000;
constexpr uint8_t GET_IMAGE[] = {0x01};
constexpr uint8_t IMAGE_TO_BUFFER[] = {0x02, 0x01};
constexpr uint8_t READ_SYSTEM[] = {0x0F};

SoftwareSerial reader(2, 3);  // RX from Schmitt buffer, TX to RD
uint16_t capacity = 0;
bool fault = false;
bool waitForRemoval = true;
bool publishing = false;
uint32_t publishedAt = 0;

static uint16_t be16(const uint8_t *bytes) {
  return (uint16_t(bytes[0]) << 8) | bytes[1];
}

static bool readByte(uint8_t &value, uint32_t start) {
  while (uint32_t(millis() - start) < ACK_TIMEOUT_MS) {
    const int received = reader.read();
    if (received >= 0) {
      value = uint8_t(received);
      return true;
    }
  }
  return false;
}

// ACK payload sizes are fixed by command. Match even the address and type.
static bool exchange(const uint8_t *command, uint8_t commandSize,
                     uint8_t *reply, uint8_t replySize) {
  const uint8_t prefix[] = {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF};
  if (reader.overflow() || reader.available()) {
    return false;
  }
  for (uint8_t byte : prefix) {
    reader.write(byte);
  }
  const uint8_t length = commandSize + 2;
  reader.write(0x01);
  reader.write(uint8_t(0));
  reader.write(length);
  uint16_t checksum = 0x01 + length;
  for (uint8_t i = 0; i < commandSize; ++i) {
    reader.write(command[i]);
    checksum += command[i];
  }
  reader.write(uint8_t(checksum >> 8));
  reader.write(uint8_t(checksum));

  const uint32_t start = millis();
  uint8_t byte;
  for (uint8_t expected : prefix) {
    if (!readByte(byte, start) || byte != expected) {
      return false;
    }
  }
  const uint8_t ackLength = replySize + 2;
  if (!readByte(byte, start) || byte != 0x07 ||
      !readByte(byte, start) || byte != 0 ||
      !readByte(byte, start) || byte != ackLength) {
    return false;
  }
  checksum = 0x07 + ackLength;
  for (uint8_t i = 0; i < replySize; ++i) {
    if (!readByte(reply[i], start)) {
      return false;
    }
    checksum += reply[i];
  }
  uint8_t receivedChecksum[2];
  if (!readByte(receivedChecksum[0], start) ||
      !readByte(receivedChecksum[1], start) || be16(receivedChecksum) != checksum) {
    return false;
  }
  // At 57600 8N1 a following byte can still be arriving when the checksum is read.
  delay(1);
  return !reader.overflow() && !reader.available();
}

static void writeData(uint16_t id, uint8_t conf) {
  // QA carries ID4. Send ID11 first so it reaches QH at the latch edge.
  for (int8_t bit = 11; bit >= 4; --bit) {
    digitalWrite(ID_SER_PIN, (id >> bit) & 1);
    digitalWrite(ID_CLOCK_PIN, HIGH);
    digitalWrite(ID_CLOCK_PIN, LOW);
  }
  digitalWrite(ID_LATCH_PIN, HIGH);
  digitalWrite(ID_LATCH_PIN, LOW);

  uint8_t parity = 0;
  for (uint8_t bit = 0; bit < 4; ++bit) {
    const uint8_t idBit = (id >> bit) & 1;
    digitalWrite(ID_PINS[bit], idBit);
    digitalWrite(CONF_PINS[bit], (conf >> bit) & 1);
  }
  for (uint8_t bit = 0; bit < 12; ++bit) {
    parity ^= (id >> bit) & 1;
  }
  digitalWrite(PAR_PIN, parity);
}

static void withdraw() {
  digitalWrite(VALID_PIN, LOW);
  delay(1);
  writeData(0, 0);
  publishing = false;
}

static void stopOnFault() {
  withdraw();
  fault = true;
  digitalWrite(FAULT_LED, HIGH);
}

void setup() {
  digitalWrite(VALID_PIN, LOW);
  pinMode(VALID_PIN, OUTPUT);
  digitalWrite(ID_OE_N_PIN, HIGH);
  pinMode(ID_OE_N_PIN, OUTPUT);
  for (uint8_t pin : ID_SHIFT_PINS) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
  }
  writeData(0, 0);
  digitalWrite(ID_OE_N_PIN, LOW);
  for (uint8_t bit = 0; bit < 4; ++bit) {
    pinMode(ID_PINS[bit], OUTPUT);
    pinMode(CONF_PINS[bit], OUTPUT);
  }
  pinMode(PAR_PIN, OUTPUT);
  pinMode(FAULT_LED, OUTPUT);
  digitalWrite(FAULT_LED, LOW);

  wdt_enable(WDTO_4S);
  reader.begin(57600);
  delay(500);
  while (reader.available()) {
    reader.read();
  }
  uint8_t parameters[17];
  if (!exchange(READ_SYSTEM, sizeof READ_SYSTEM, parameters, sizeof parameters) ||
      parameters[0] != 0 || be16(parameters + 15) != 6) {
    stopOnFault();
    return;
  }
  capacity = be16(parameters + 5);
  if (capacity == 0) {
    stopOnFault();
  }
  if (capacity > MAX_USERS) {
    capacity = MAX_USERS;
  }
}

void loop() {
  wdt_reset();
  if (fault) {
    return;
  }
  if (publishing) {
    if (uint32_t(millis() - publishedAt) >= VALID_MS) {
      withdraw();
    }
    return;
  }

  uint8_t status;
  if (!exchange(GET_IMAGE, sizeof GET_IMAGE, &status, 1)) {
    stopOnFault();
    return;
  }
  if (status == 0x02) {  // no finger
    waitForRemoval = false;
    delay(50);
    return;
  }
  if (status == 0x03) {  // image acquisition failed
    waitForRemoval = true;
    delay(50);
    return;
  }
  if (status != 0) {
    stopOnFault();
    return;
  }
  if (waitForRemoval) {
    delay(50);
    return;
  }

  waitForRemoval = true;
  wdt_reset();
  if (!exchange(IMAGE_TO_BUFFER, sizeof IMAGE_TO_BUFFER, &status, 1)) {
    stopOnFault();
    return;
  }
  if (status == 0x06 || status == 0x07 || status == 0x15) {
    return;  // unusable image
  }
  if (status != 0) {
    stopOnFault();
    return;
  }

  const uint8_t search[] = {0x04, 0x01, 0x00, 0x00,
                            uint8_t(capacity >> 8), uint8_t(capacity)};
  uint8_t result[5];
  wdt_reset();
  if (!exchange(search, sizeof search, result, sizeof result)) {
    stopOnFault();
    return;
  }
  if (result[0] == 0x09) {
    return;  // no match
  }
  const uint16_t page = be16(result + 1);
  if (result[0] != 0 || page >= capacity) {
    stopOnFault();
    return;
  }

  const uint16_t score = be16(result + 3);
  writeData(page + 1, score > 255 ? 15 : uint8_t(score >> 4));
  delay(1);
  digitalWrite(VALID_PIN, HIGH);
  publishedAt = millis();
  publishing = true;
}
