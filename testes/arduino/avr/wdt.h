#pragma once
constexpr int WDTO_4S = 8;
void wdt_enable(int period);
void wdt_reset();
