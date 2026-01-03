#include <Arduino.h>
#include "SPIFFS.h"

extern "C"
{
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}

void setup()
{
  Serial.begin(115200);
  if (!SPIFFS.begin(true))
  {
    Serial.println("An error has occurred while mounting SPIFFS");
    return;
  }
  Serial.println("SPIFFS mounted successfully");

  // Initialize Lua
  lua_State *L = luaL_newstate();
  luaL_openlibs(L);
  Serial.println("Lua interpreter initialized");

  // Load and run the Lua script from SPIFFS
  File luaFile = SPIFFS.open("/main.lua", "r");
  if (!luaFile)
  {
    Serial.println("Failed to open Lua script");
    lua_close(L);
    return;
  }

  // Read the file content
  String luaScript = "";
  while (luaFile.available())
  {
    luaScript += (char)luaFile.read();
  }
  luaFile.close();

  Serial.println("Running Lua script...");

  // Execute the Lua script
  if (luaL_dostring(L, luaScript.c_str()) != LUA_OK)
  {
    Serial.print("Lua error: ");
    Serial.println(lua_tostring(L, -1));
    lua_pop(L, 1);
  }
  else
  {
    Serial.println("Lua script executed successfully");
  }

  lua_close(L);
}

void loop()
{
  // Main loop - add your code here if needed
}