#pragma once
// Wi-Fi and HTTPS download
#include <Arduino.h>

bool wifiConnect();                             // true = connected
bool httpsGet(const char* url, String& reply);  // true = reply received
