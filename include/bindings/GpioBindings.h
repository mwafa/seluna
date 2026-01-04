#ifndef GPIO_BINDINGS_H
#define GPIO_BINDINGS_H

extern "C"
{
#include "lua.h"
}

class GpioBindings
{
public:
  static void registerBindings(lua_State *L);

private:
  // Digital I/O
  static int lua_pinMode(lua_State *L);
  static int lua_digitalWrite(lua_State *L);
  static int lua_digitalRead(lua_State *L);

  // Analog I/O
  static int lua_analogRead(lua_State *L);
  static int lua_analogWrite(lua_State *L);

  // PWM
  static int lua_ledcSetup(lua_State *L);
  static int lua_ledcAttachPin(lua_State *L);
  static int lua_ledcWrite(lua_State *L);

  // Utility
  static int lua_delay(lua_State *L);
  static int lua_delayMicroseconds(lua_State *L);
  static int lua_millis(lua_State *L);
  static int lua_micros(lua_State *L);
};

#endif // GPIO_BINDINGS_H
