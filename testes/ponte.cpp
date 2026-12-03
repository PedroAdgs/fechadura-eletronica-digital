#include <array>
#include <cassert>
#include <deque>
#include <iostream>
#include <utility>
#include <vector>

#include "../firmware/ponte/ponte.ino"

using Bytes = std::vector<uint8_t>;

enum class Defect { none, silent, truncated, address, type, length, checksum,
                    trailing, delayedTrailing, overflow };

// Physical Arduino pins from J1/A1 and the mounting table, independent of the sketch.
constexpr std::array<int, 4> BUS_ID = {8, 9, 10, 11};
constexpr std::array<int, 4> BUS_CONF = {14, 15, 16, 17};
constexpr int BUS_PAR = 4;
constexpr int BUS_VALID = 5;
constexpr int BUS_FAULT = 13;

struct Transaction {
  Bytes command;
  Bytes response;
  Defect defect;
};

static std::deque<Transaction> transactions;
static std::deque<uint8_t> incoming;
static Bytes outgoing;
static bool overrun, pendingByte;
static uint32_t byteQueuedAt;
static std::array<uint8_t, 20> levels, modes;
static uint32_t ms, lastDataWrite, lastValidFall;
static int raised;
static bool watching;

uint32_t millis() { return ms; }
void delay(uint32_t time) { ms += time; }
void pinMode(uint8_t pin, uint8_t mode) { modes.at(pin) = mode; }
void digitalWrite(uint8_t pin, uint8_t value) {
  if (pin == BUS_VALID) {
    if (value == HIGH) {
      assert(ms - lastDataWrite >= 1);
      ++raised;
    }
    lastValidFall = ms;
  } else if (pin != BUS_FAULT) {
    assert(!levels[BUS_VALID]);
    if (raised) {
      assert(ms - lastValidFall >= 1);
    }
    lastDataWrite = ms;
  }
  levels.at(pin) = value;
}
void wdt_enable(int period) { assert(period == WDTO_4S); watching = true; }
void wdt_reset() { assert(watching); }

static Bytes frame(uint8_t type, const Bytes &payload) {
  Bytes bytes = {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, type, 0,
                 static_cast<uint8_t>(payload.size() + 2)};
  bytes.insert(bytes.end(), payload.begin(), payload.end());
  int sum = 0;
  for (size_t i = 6; i < bytes.size(); ++i) {
    sum += bytes[i];
  }
  bytes.push_back(sum / 256);
  bytes.push_back(sum % 256);
  return bytes;
}

SoftwareSerial::SoftwareSerial(uint8_t rx, uint8_t tx) { assert(rx == 2 && tx == 3); }
void SoftwareSerial::begin(uint32_t baud) { assert(baud == 57600); }
int SoftwareSerial::available() {
  if (pendingByte && uint32_t(ms - byteQueuedAt) >= 1) {
    incoming.push_back(0xEF);
    pendingByte = false;
  }
  return static_cast<int>(incoming.size());
}
bool SoftwareSerial::overflow() { return std::exchange(overrun, false); }
int SoftwareSerial::read() {
  if (!available()) {
    ++ms;
    return -1;
  }
  const auto first = incoming.front();
  incoming.pop_front();
  return first;
}
void SoftwareSerial::write(uint8_t value) {
  assert(!transactions.empty());
  const auto &expected = transactions.front().command;
  assert(outgoing.size() < expected.size());
  assert(value == expected[outgoing.size()]);
  outgoing.push_back(value);
  if (outgoing.size() < expected.size()) {
    return;
  }
  const auto next = transactions.front();
  transactions.pop_front();
  outgoing.clear();
  auto answer = next.response;
  switch (next.defect) {
    case Defect::none: break;
    case Defect::silent: answer.clear(); break;
    case Defect::truncated: answer.pop_back(); break;
    case Defect::address: answer[2] ^= 1; break;
    case Defect::type: answer[6] = 2; break;
    case Defect::length: answer[7] = 1; break;
    case Defect::checksum: answer.back() ^= 1; break;
    case Defect::trailing: answer.push_back(0xEF); break;
    case Defect::delayedTrailing:
      pendingByte = true;
      byteQueuedAt = ms;
      break;
    case Defect::overflow: overrun = true; break;
  }
  incoming.insert(incoming.end(), answer.begin(), answer.end());
}

static void respond(Bytes command, Bytes response, Defect defect = Defect::none) {
  transactions.push_back({frame(1, command), frame(7, response), defect});
}

static void boot(uint32_t start = 0, uint16_t slots = 1000, uint8_t baud = 6) {
  transactions.clear();
  incoming = {0x55};  // boot byte from sensor
  outgoing.clear();
  modes.fill(0);
  levels.fill(0);
  watching = publishing = fault = overrun = pendingByte = false;
  waitForRemoval = true;
  publishedAt = capacity = raised = 0;
  ms = start;
  respond({0x0F}, {0, 0, 0, 0, 0, uint8_t(slots >> 8), uint8_t(slots), 0, 3,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 2, 0, baud});
  setup();
  assert(transactions.empty() && !levels[BUS_VALID] && modes[BUS_VALID] == OUTPUT);
  assert(modes[BUS_PAR] == OUTPUT && modes[BUS_FAULT] == OUTPUT);
  for (size_t bit = 0; bit < BUS_ID.size(); ++bit) {
    assert(modes[BUS_ID[bit]] == OUTPUT && modes[BUS_CONF[bit]] == OUTPUT);
  }
}

static void noFinger() {
  respond({1}, {2});
  loop();
  assert(!levels[BUS_VALID]);
}

static void capture(uint8_t imageStatus = 0) {
  respond({1}, {0});
  respond({2, 1}, {imageStatus});
}
static void search(uint16_t id, uint16_t confidence, uint8_t code = 0, Defect defect = Defect::none) {
  respond({4, 1, 0, 0, 3, 232}, {code, uint8_t(id >> 8), uint8_t(id),
                                 uint8_t(confidence >> 8), uint8_t(confidence)}, defect);
}
static void verifyBus(uint8_t id, uint8_t confidence, bool valid) {
  int parity = 0;
  for (size_t i = 0; i < 4; ++i) {
    assert(levels[BUS_ID[i]] == ((id >> i) & 1));
    assert(levels[BUS_CONF[i]] == ((confidence >> i) & 1));
    parity ^= (id >> i) & 1;
  }
  assert(levels[BUS_PAR] == parity && levels[BUS_VALID] == valid);
}
static void verifyFault() {
  verifyBus(0, 0, false);
  assert(levels[BUS_FAULT] && raised == 0);
  loop();  // no new command and no rearm
  assert(transactions.empty());
}

static void verifyManualFrames() {
  // Literal envelopes transcribed/calculated from the SEN0188 command tables.
  // Search Buffer 1, start 0, 1000 slots. ACK contains ID 6 and score 0x00A0.
  boot();
  noFinger();
  transactions.push_back({
      {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x00, 0x03, 0x01, 0x00, 0x05},
      {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x07, 0x00, 0x03, 0x00, 0x00, 0x0A},
      Defect::none});
  transactions.push_back({
      {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x00, 0x04, 0x02, 0x01, 0x00, 0x08},
      {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x07, 0x00, 0x03, 0x00, 0x00, 0x0A},
      Defect::none});
  transactions.push_back({
      {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x00, 0x08,
       0x04, 0x01, 0x00, 0x00, 0x03, 0xE8, 0x00, 0xF9},
      {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0x07, 0x00, 0x07,
       0x00, 0x00, 0x06, 0x00, 0xA0, 0x00, 0xB4},
      Defect::none});
  loop();
  assert(transactions.empty() && raised == 1);
  verifyBus(6, 10, true);
}

int main() {
  verifyManualFrames();
  boot(0, 240);
  noFinger();
  capture();
  respond({0x04, 0x01, 0x00, 0x00, 0x00, 0xF0}, {0x00, 0x00, 0x05, 0x00, 0xA0});
  loop();
  assert(transactions.empty());
  verifyBus(5, 10, true);

  boot(0, 300);
  noFinger();
  capture();
  respond({0x04, 0x01, 0x00, 0x00, 0x01, 0x2C}, {0x00, 0x00, 0x07, 0x00, 0x90});
  loop();
  assert(transactions.empty());
  verifyBus(7, 9, true);

  for (const uint16_t id : {0, 1, 7, 8, 9, 10, 15, 16, 257, 999}) {
    for (const uint16_t score : {0, 15, 16, 127, 144, 239, 240, 255, 256, 65535}) {
      boot(UINT32_MAX - 800);
      assert(!fault);
      respond({1}, {0});
      loop();  // a finger held across reset does not publish
      verifyBus(0, 0, false);
      noFinger();
      capture();
      search(id, score);
      loop();
      const auto nibble = uint8_t(id > 15 ? 15 : id);
      const auto scaled = uint8_t(score > 255 ? 15 : score / 16);
      verifyBus(nibble, scaled, true);
      delay(2999);
      loop();
      verifyBus(nibble, scaled, true);
      delay(1);
      loop();
      verifyBus(0, 0, false);
      respond({1}, {0});
      loop();  // still the same finger
      verifyBus(0, 0, false);
      assert(raised == 1);
    }
  }
  // Varre os dois campos completos de forma independente, além dos cruzamentos acima.
  for (uint32_t score = 0; score <= UINT16_MAX; ++score) {
    boot();
    noFinger();
    capture();
    search(5, uint16_t(score));
    loop();
    verifyBus(5, uint8_t(score > 255 ? 15 : score / 16), true);
  }
  for (uint16_t id = 0; id < 1000; ++id) {
    boot();
    noFinger();
    capture();
    search(id, 255);
    loop();
    verifyBus(id > 15 ? 15 : uint8_t(id), 15, true);
  }
  for (const auto defect : {Defect::silent, Defect::truncated, Defect::address, Defect::type,
                             Defect::length, Defect::checksum, Defect::trailing,
                             Defect::delayedTrailing, Defect::overflow}) {
    boot();
    noFinger();
    capture();
    search(1, 255, 0, defect);
    loop();
    verifyFault();
  }
  boot();
  noFinger();
  capture();
  search(0, 0, 0x09);
  loop();
  assert(!fault && !raised);
  verifyBus(0, 0, false);
  respond({1}, {0});
  loop();
  assert(transactions.empty() && !raised);
  for (auto status : {0x06, 0x07, 0x15}) {
    noFinger();
    capture(uint8_t(status));
    loop();
    assert(!fault && !raised);
  }
  noFinger();
  capture();
  search(1000, 255);
  loop();
  verifyFault();

  boot();
  respond({1}, {1});
  loop();
  verifyFault();

  boot(UINT32_MAX - 1000);
  noFinger();
  respond({1}, {0}, Defect::silent);
  loop();
  verifyFault();
  boot(0, 7);
  verifyFault();
  boot(0, 1000, 2);
  verifyFault();

  std::cout << "Ponte: 65536 scores, 1000 IDs, 100 cruzamentos, temporização e falhas UART verificados\n";
}
