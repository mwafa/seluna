#ifndef I2C_BINDINGS_H
#define I2C_BINDINGS_H

extern "C"
{
#include "lua.h"
}

class I2cBindings
{
public:
  static void registerBindings(lua_State *L);

private:
  static int lua_i2c_begin(lua_State *L);
  static int lua_i2c_write(lua_State *L);
  static int lua_i2c_read(lua_State *L);
  static int lua_i2c_writeReg(lua_State *L);
  static int lua_i2c_readReg(lua_State *L);
  static int lua_i2c_scan(lua_State *L);
};

#endif
