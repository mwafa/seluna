#include "bindings/I2cBindings.h"
#include <Wire.h>
#include <Arduino.h>

extern "C"
{
#include "lauxlib.h"
}

// Begin I2C communication
// I2C.begin(sda, scl, frequency)
int I2cBindings::lua_i2c_begin(lua_State *L)
{
  int sda = luaL_optinteger(L, 1, 21);      // Default SDA pin
  int scl = luaL_optinteger(L, 2, 22);      // Default SCL pin
  int freq = luaL_optinteger(L, 3, 100000); // Default 100kHz

  bool success = Wire.begin(sda, scl, freq);
  lua_pushboolean(L, success);
  return 1;
}

// Write data to I2C device
// I2C.write(address, data)
// data can be number or string
int I2cBindings::lua_i2c_write(lua_State *L)
{
  int addr = luaL_checkinteger(L, 1);

  Wire.beginTransmission(addr);

  if (lua_type(L, 2) == LUA_TSTRING)
  {
    size_t len;
    const char *data = lua_tolstring(L, 2, &len);
    Wire.write((const uint8_t *)data, len);
  }
  else if (lua_type(L, 2) == LUA_TNUMBER)
  {
    int value = lua_tointeger(L, 2);
    Wire.write(value);
  }

  int result = Wire.endTransmission();
  lua_pushboolean(L, result == 0);
  return 1;
}

// Read data from I2C device
// I2C.read(address, length) -> string
int I2cBindings::lua_i2c_read(lua_State *L)
{
  int addr = luaL_checkinteger(L, 1);
  int len = luaL_checkinteger(L, 2);

  Wire.requestFrom(addr, len);

  luaL_Buffer buf;
  luaL_buffinit(L, &buf);

  while (Wire.available())
  {
    char c = Wire.read();
    luaL_addchar(&buf, c);
  }

  luaL_pushresult(&buf);
  return 1;
}

// Write to register
// I2C.writeReg(address, register, data)
int I2cBindings::lua_i2c_writeReg(lua_State *L)
{
  int addr = luaL_checkinteger(L, 1);
  int reg = luaL_checkinteger(L, 2);
  int data = luaL_checkinteger(L, 3);

  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(data);
  int result = Wire.endTransmission();

  lua_pushboolean(L, result == 0);
  return 1;
}

// Read from register
// I2C.readReg(address, register, length) -> string
int I2cBindings::lua_i2c_readReg(lua_State *L)
{
  int addr = luaL_checkinteger(L, 1);
  int reg = luaL_checkinteger(L, 2);
  int len = luaL_checkinteger(L, 3);

  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission(false);

  Wire.requestFrom(addr, len);

  luaL_Buffer buf;
  luaL_buffinit(L, &buf);

  while (Wire.available())
  {
    char c = Wire.read();
    luaL_addchar(&buf, c);
  }

  luaL_pushresult(&buf);
  return 1;
}

// Scan I2C bus for devices
// I2C.scan() -> table of addresses
int I2cBindings::lua_i2c_scan(lua_State *L)
{
  lua_newtable(L);
  int index = 1;

  for (int addr = 1; addr < 127; addr++)
  {
    Wire.beginTransmission(addr);
    int error = Wire.endTransmission();

    if (error == 0)
    {
      lua_pushinteger(L, addr);
      lua_rawseti(L, -2, index++);
    }
  }

  return 1;
}

// Register I2C module
void I2cBindings::registerBindings(lua_State *L)
{
  // Get package.preload
  lua_getglobal(L, "package");
  lua_getfield(L, -1, "preload");

  // Create loader function
  lua_pushcfunction(L, [](lua_State *L) -> int
                    {
    // Create I2C module table
    lua_newtable(L);

    // Register functions
    lua_pushcfunction(L, lua_i2c_begin);
    lua_setfield(L, -2, "begin");

    lua_pushcfunction(L, lua_i2c_write);
    lua_setfield(L, -2, "write");

    lua_pushcfunction(L, lua_i2c_read);
    lua_setfield(L, -2, "read");

    lua_pushcfunction(L, lua_i2c_writeReg);
    lua_setfield(L, -2, "writeReg");

    lua_pushcfunction(L, lua_i2c_readReg);
    lua_setfield(L, -2, "readReg");

    lua_pushcfunction(L, lua_i2c_scan);
    lua_setfield(L, -2, "scan");

    return 1; });

  // Set as preload["i2c"]
  lua_setfield(L, -2, "i2c");

  lua_pop(L, 2); // Pop preload and package
}
