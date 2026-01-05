#include "core/LuaRunner.h"
#include "filesystem/FileSystemManager.h"
#include "bindings/RpiGpioBindings.h"
#include "bindings/I2cBindings.h"

extern "C"
{
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}

// Custom loader function for require() to load from SPIFFS
static int spiffs_loader(lua_State *L)
{
  const char *moduleName = lua_tostring(L, 1);

  // Try different path patterns
  String paths[] = {
      String("/") + moduleName + ".lua",
      String("/lib/") + moduleName + ".lua",
      String("/modules/") + moduleName + ".lua",
      moduleName};

  for (int i = 0; i < 4; i++)
  {
    String content = FileSystemManager::readFile(paths[i].c_str());
    if (content.length() > 0)
    {
      // Load the module content
      if (luaL_loadstring(L, content.c_str()) == LUA_OK)
      {
        Serial.printf("Loaded module: %s from %s\n", moduleName, paths[i].c_str());
        return 1; // Return the loaded chunk
      }
      else
      {
        return luaL_error(L, "error loading module '%s': %s",
                          moduleName, lua_tostring(L, -1));
      }
    }
  }

  // Module not found
  lua_pushfstring(L, "\n\tno file '%s.lua' in SPIFFS", moduleName);
  return 1;
}

LuaRunner::LuaRunner() : L(nullptr), scriptContent(""), initialized(false)
{
}

LuaRunner::~LuaRunner()
{
  cleanup();
}

bool LuaRunner::init()
{
  if (initialized)
  {
    Serial.println("Lua already initialized");
    return true;
  }

  L = luaL_newstate();
  if (L == nullptr)
  {
    Serial.println("Failed to create Lua state");
    return false;
  }

  luaL_openlibs((lua_State *)L);
  setupCustomLoader();

  // Register Raspberry Pi style GPIO bindings
  RpiGpioBindings::registerBindings((lua_State *)L);

  // Register I2C bindings
  I2cBindings::registerBindings((lua_State *)L);

  initialized = true;
  Serial.println("Lua interpreter initialized");
  return true;
}

void LuaRunner::setupCustomLoader()
{
  // Register custom SPIFFS loader for require()
  lua_getglobal((lua_State *)L, "package");
  lua_getfield((lua_State *)L, -1, "searchers");

  // Insert our custom loader at position 2 (after preload, before Lua path)
  int numSearchers = lua_rawlen((lua_State *)L, -1);
  for (int i = numSearchers; i >= 2; i--)
  {
    lua_rawgeti((lua_State *)L, -1, i);
    lua_rawseti((lua_State *)L, -2, i + 1);
  }

  lua_pushcfunction((lua_State *)L, spiffs_loader);
  lua_rawseti((lua_State *)L, -2, 2);

  lua_pop((lua_State *)L, 2); // Pop searchers and package

  Serial.println("Custom SPIFFS loader registered");
}

bool LuaRunner::loadScript(const char *path)
{
  String content = FileSystemManager::readFile(path);
  if (content.length() == 0)
  {
    Serial.printf("Failed to load script: %s\n", path);
    return false;
  }

  scriptContent = content;
  Serial.printf("Loaded Lua script: %s (%d bytes)\n", path, content.length());
  return true;
}

bool LuaRunner::loadScriptFromString(const String &script)
{
  if (script.length() == 0)
  {
    Serial.println("Empty script provided");
    return false;
  }

  scriptContent = script;
  Serial.printf("Loaded script from string (%d bytes)\n", script.length());
  return true;
}

bool LuaRunner::runScript()
{
  if (!initialized || L == nullptr)
  {
    Serial.println("Lua not initialized");
    return false;
  }

  if (scriptContent.length() == 0)
  {
    Serial.println("No script loaded");
    return false;
  }

  Serial.println("Running Lua script...");

  if (luaL_dostring((lua_State *)L, scriptContent.c_str()) != LUA_OK)
  {
    Serial.print("Lua error: ");
    Serial.println(lua_tostring((lua_State *)L, -1));
    lua_pop((lua_State *)L, 1);
    return false;
  }

  Serial.println("Lua script executed successfully");
  return true;
}

bool LuaRunner::executeFile(const char *path)
{
  if (loadScript(path))
  {
    return runScript();
  }
  return false;
}

bool LuaRunner::isInitialized() const
{
  return initialized;
}

void LuaRunner::cleanup()
{
  if (L != nullptr)
  {
    lua_close((lua_State *)L);
    L = nullptr;
    initialized = false;
    Serial.println("Lua interpreter closed");
  }
  scriptContent = "";
}
