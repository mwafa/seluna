#ifndef RPI_GPIO_BINDINGS_H
#define RPI_GPIO_BINDINGS_H

extern "C"
{
#include "lua.h"
}

class RpiGpioBindings
{
public:
  static void registerBindings(lua_State *L);

private:
  // GPIO module functions
  static int lua_gpio_setup(lua_State *L);
  static int lua_gpio_output(lua_State *L);
  static int lua_gpio_input(lua_State *L);
  static int lua_gpio_toggle(lua_State *L);
  static int lua_gpio_analog_read(lua_State *L);
  static int lua_gpio_sleep(lua_State *L);
  static int lua_gpio_wait_for_edge(lua_State *L);
  static int lua_gpio_cleanup(lua_State *L);

  // PWM functions
  static int lua_gpio_pwm_new(lua_State *L);
  static int lua_gpio_pwm_start(lua_State *L);
  static int lua_gpio_pwm_change_duty_cycle(lua_State *L);
  static int lua_gpio_pwm_change_frequency(lua_State *L);
  static int lua_gpio_pwm_stop(lua_State *L);

  // Helper functions
  static int createGpioModule(lua_State *L);
};

#endif // RPI_GPIO_BINDINGS_H
