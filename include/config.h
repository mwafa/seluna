#ifndef CONFIG_H
#define CONFIG_H

// Serial configuration
#define SERIAL_BAUD_RATE 115200

// File system configuration
#define FS_FORMAT_ON_FAIL true

// Lua configuration
#define LUA_MAIN_SCRIPT "/main.lua"
#define LUA_AUTO_CLEANUP true

// Debug configuration
#define DEBUG_ENABLED true

#if DEBUG_ENABLED
#define DEBUG_PRINT(x) Serial.print(x)
#define DEBUG_PRINTLN(x) Serial.println(x)
#define DEBUG_PRINTF(fmt, ...) Serial.printf(fmt, __VA_ARGS__)
#else
#define DEBUG_PRINT(x)
#define DEBUG_PRINTLN(x)
#define DEBUG_PRINTF(fmt, ...)
#endif

#endif // CONFIG_H
