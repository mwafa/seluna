#ifndef LUA_RUNNER_H
#define LUA_RUNNER_H

#include <Arduino.h>

class LuaRunner
{
public:
  LuaRunner();
  ~LuaRunner();

  bool init();
  bool loadScript(const char *path);
  bool loadScriptFromString(const String &script);
  bool runScript();
  bool executeFile(const char *path);
  void cleanup();

  bool isInitialized() const;

private:
  void *L; // lua_State pointer (using void* to avoid exposing Lua headers)
  String scriptContent;
  bool initialized;

  void setupCustomLoader();
};

#endif // LUA_RUNNER_H
