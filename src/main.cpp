#include <Arduino.h>
#include "config.h"
#include "filesystem/FileSystemManager.h"
#include "core/LuaRunner.h"

LuaRunner luaRunner;

void setup()
{
  Serial.begin(SERIAL_BAUD_RATE);
  delay(1000); // Wait for serial connection

  Serial.println("\n=== Seluna - Lua on ESP32 ===");

  // Initialize file system
  if (!FileSystemManager::init(FS_FORMAT_ON_FAIL))
  {
    Serial.println("ERROR: File system initialization failed");
    return;
  }

// List files for debugging
#if DEBUG_ENABLED
  FileSystemManager::listFiles("/");
#endif

  // Initialize Lua interpreter
  if (!luaRunner.init())
  {
    Serial.println("ERROR: Lua initialization failed");
    return;
  }

  // Execute main Lua script
  Serial.printf("\nExecuting %s...\n", LUA_MAIN_SCRIPT);
  if (!luaRunner.executeFile(LUA_MAIN_SCRIPT))
  {
    Serial.println("ERROR: Failed to execute main script");
  }

// Clean up if auto-cleanup is enabled
#if LUA_AUTO_CLEANUP
  luaRunner.cleanup();
#endif

  Serial.println("\n=== Setup Complete ===\n");
}

void loop()
{
  // Main loop - add your code here if needed
}