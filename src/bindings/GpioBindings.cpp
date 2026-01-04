#include "bindings/GpioBindings.h"
#include <Arduino.h>

extern "C"
{
#include "lauxlib.h"
}

void GpioBindings::registerBindings(lua_State *L)
{
  // Digital I/O
  lua_register(L, "pinMode", lua_pinMode);
  lua_register(L, "digitalWrite", lua_digitalWrite);
  lua_register(L, "digitalRead", lua_digitalRead);

  // Analog I/O
  lua_register(L, "analogRead", lua_analogRead);
  lua_register(L, "analogWrite", lua_analogWrite);

  // PWM (LEDC)
  lua_register(L, "ledcSetup", lua_ledcSetup);
  lua_register(L, "ledcAttachPin", lua_ledcAttachPin);
  lua_register(L, "ledcWrite", lua_ledcWrite);

  // Utility functions
  lua_register(L, "delay", lua_delay);
  lua_register(L, "delayMicroseconds", lua_delayMicroseconds);
  lua_register(L, "millis", lua_millis);
  lua_register(L, "micros", lua_micros);

  // GPIO modes as global constants
  lua_pushinteger(L, INPUT);
  lua_setglobal(L, "INPUT");

  lua_pushinteger(L, OUTPUT);
  lua_setglobal(L, "OUTPUT");

  lua_pushinteger(L, INPUT_PULLUP);
  lua_setglobal(L, "INPUT_PULLUP");

  lua_pushinteger(L, INPUT_PULLDOWN);
  lua_setglobal(L, "INPUT_PULLDOWN");

  // Digital levels
  lua_pushinteger(L, HIGH);
  lua_setglobal(L, "HIGH");

  lua_pushinteger(L, LOW);
  lua_setglobal(L, "LOW");

  Serial.println("GPIO bindings registered");
}

// pinMode(pin, mode)
int GpioBindings::lua_pinMode(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int mode = luaL_checkinteger(L, 2);

  pinMode(pin, mode);
  return 0;
}

// digitalWrite(pin, value)
int GpioBindings::lua_digitalWrite(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int value = luaL_checkinteger(L, 2);

  digitalWrite(pin, value);
  return 0;
}

// value = digitalRead(pin)
int GpioBindings::lua_digitalRead(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);

  int value = digitalRead(pin);
  lua_pushinteger(L, value);
  return 1;
}

// value = analogRead(pin)
int GpioBindings::lua_analogRead(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);

  int value = analogRead(pin);
  lua_pushinteger(L, value);
  return 1;
}

// analogWrite(pin, value) - alias for ledcWrite on ESP32
int GpioBindings::lua_analogWrite(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int value = luaL_checkinteger(L, 2);

  analogWrite(pin, value);
  return 0;
}

// channel = ledcSetup(channel, freq, resolution)
int GpioBindings::lua_ledcSetup(lua_State *L)
{
  int channel = luaL_checkinteger(L, 1);
  double freq = luaL_checknumber(L, 2);
  int resolution = luaL_checkinteger(L, 3);

  double result = ledcSetup(channel, freq, resolution);
  lua_pushnumber(L, result);
  return 1;
}

// ledcAttachPin(pin, channel)
int GpioBindings::lua_ledcAttachPin(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int channel = luaL_checkinteger(L, 2);

  ledcAttachPin(pin, channel);
  return 0;
}

// ledcWrite(channel, duty)
int GpioBindings::lua_ledcWrite(lua_State *L)
{
  int channel = luaL_checkinteger(L, 1);
  int duty = luaL_checkinteger(L, 2);

  ledcWrite(channel, duty);
  return 0;
}

// delay(ms)
int GpioBindings::lua_delay(lua_State *L)
{
  int ms = luaL_checkinteger(L, 1);

  delay(ms);
  return 0;
}

// delayMicroseconds(us)
int GpioBindings::lua_delayMicroseconds(lua_State *L)
{
  int us = luaL_checkinteger(L, 1);

  delayMicroseconds(us);
  return 0;
}

// time = millis()
int GpioBindings::lua_millis(lua_State *L)
{
  unsigned long time = millis();
  lua_pushinteger(L, time);
  return 1;
}

// time = micros()
int GpioBindings::lua_micros(lua_State *L)
{
  unsigned long time = micros();
  lua_pushinteger(L, time);
  return 1;
}
