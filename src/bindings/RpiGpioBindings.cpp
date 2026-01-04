#include "bindings/RpiGpioBindings.h"
#include <Arduino.h>
#include <map>

extern "C" {
#include "lauxlib.h"
}

// PWM channel management
static std::map<int, int> pin_to_channel;
static int next_channel = 0;

// PWM data structure
struct PWMData {
  int pin;
  int channel;
  double frequency;
  int resolution;
};

void RpiGpioBindings::registerBindings(lua_State *L)
{
  // Create GPIO module table
  lua_newtable(L);
  
  // Register functions
  lua_pushcfunction(L, lua_gpio_setup);
  lua_setfield(L, -2, "setup");
  
  lua_pushcfunction(L, lua_gpio_output);
  lua_setfield(L, -2, "output");
  
  lua_pushcfunction(L, lua_gpio_input);
  lua_setfield(L, -2, "input");
  
  lua_pushcfunction(L, lua_gpio_toggle);
  lua_setfield(L, -2, "toggle");
  
  lua_pushcfunction(L, lua_gpio_analog_read);
  lua_setfield(L, -2, "analog_read");
  
  lua_pushcfunction(L, lua_gpio_sleep);
  lua_setfield(L, -2, "sleep");
  
  lua_pushcfunction(L, lua_gpio_wait_for_edge);
  lua_setfield(L, -2, "wait_for_edge");
  
  lua_pushcfunction(L, lua_gpio_cleanup);
  lua_setfield(L, -2, "cleanup");
  
  lua_pushcfunction(L, lua_gpio_pwm_new);
  lua_setfield(L, -2, "PWM");
  
  // Constants
  lua_pushinteger(L, OUTPUT);
  lua_setfield(L, -2, "OUT");
  
  lua_pushinteger(L, INPUT);
  lua_setfield(L, -2, "IN");
  
  lua_pushinteger(L, INPUT_PULLUP);
  lua_setfield(L, -2, "IN_PULLUP");
  
  lua_pushinteger(L, INPUT_PULLDOWN);
  lua_setfield(L, -2, "IN_PULLDOWN");
  
  lua_pushinteger(L, HIGH);
  lua_setfield(L, -2, "HIGH");
  
  lua_pushinteger(L, LOW);
  lua_setfield(L, -2, "LOW");
  
  // Store as preloaded module
  lua_getglobal(L, "package");
  lua_getfield(L, -1, "preload");
  lua_pushvalue(L, -3);  // Copy the GPIO table
  lua_setfield(L, -2, "gpio");
  lua_pop(L, 2);  // Pop preload and package
  
  lua_pop(L, 1);  // Pop GPIO table
  
  Serial.println("Raspberry Pi style GPIO bindings registered");
}

// GPIO.setup(pin, mode)
int RpiGpioBindings::lua_gpio_setup(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int mode = luaL_checkinteger(L, 2);
  
  pinMode(pin, mode);
  return 0;
}

// GPIO.output(pin, value)
int RpiGpioBindings::lua_gpio_output(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int value;
  
  // Support boolean or integer
  if (lua_isboolean(L, 2)) {
    value = lua_toboolean(L, 2) ? HIGH : LOW;
  } else {
    value = luaL_checkinteger(L, 2);
  }
  
  digitalWrite(pin, value);
  return 0;
}

// value = GPIO.input(pin)
int RpiGpioBindings::lua_gpio_input(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  
  int value = digitalRead(pin);
  lua_pushinteger(L, value);
  return 1;
}

// GPIO.toggle(pin)
int RpiGpioBindings::lua_gpio_toggle(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  
  int current = digitalRead(pin);
  digitalWrite(pin, current == HIGH ? LOW : HIGH);
  return 0;
}

// value = GPIO.analog_read(pin)
int RpiGpioBindings::lua_gpio_analog_read(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  
  int value = analogRead(pin);
  lua_pushinteger(L, value);
  return 1;
}

// GPIO.sleep(seconds)
int RpiGpioBindings::lua_gpio_sleep(lua_State *L)
{
  double seconds = luaL_checknumber(L, 1);
  
  delay((int)(seconds * 1000));
  return 0;
}

// success = GPIO.wait_for_edge(pin, state, timeout)
int RpiGpioBindings::lua_gpio_wait_for_edge(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  int state = luaL_checkinteger(L, 2);
  int timeout = luaL_optinteger(L, 3, 5000);
  
  unsigned long start = millis();
  
  while (millis() - start < (unsigned long)timeout) {
    if (digitalRead(pin) == state) {
      lua_pushboolean(L, 1);
      return 1;
    }
    delay(1);
  }
  
  lua_pushboolean(L, 0);
  return 1;
}

// GPIO.cleanup([pin])
int RpiGpioBindings::lua_gpio_cleanup(lua_State *L)
{
  if (lua_gettop(L) > 0) {
    // Cleanup specific pin
    int pin = luaL_checkinteger(L, 1);
    if (pin_to_channel.count(pin)) {
      int channel = pin_to_channel[pin];
      ledcWrite(channel, 0);
      pin_to_channel.erase(pin);
    }
  } else {
    // Cleanup all
    for (auto& pair : pin_to_channel) {
      ledcWrite(pair.second, 0);
    }
    pin_to_channel.clear();
    next_channel = 0;
  }
  return 0;
}

// pwm = GPIO.PWM(pin, frequency, duty_cycle)
int RpiGpioBindings::lua_gpio_pwm_new(lua_State *L)
{
  int pin = luaL_checkinteger(L, 1);
  double frequency = luaL_optnumber(L, 2, 1000);
  double duty_cycle = luaL_optnumber(L, 3, 0);
  
  // Get or create channel for this pin
  int channel;
  if (pin_to_channel.count(pin)) {
    channel = pin_to_channel[pin];
  } else {
    channel = next_channel++;
    pin_to_channel[pin] = channel;
  }
  
  // Setup PWM with 8-bit resolution
  ledcSetup(channel, frequency, 8);
  ledcAttachPin(pin, channel);
  
  // Create PWM object (userdata)
  PWMData *pwm = (PWMData *)lua_newuserdata(L, sizeof(PWMData));
  pwm->pin = pin;
  pwm->channel = channel;
  pwm->frequency = frequency;
  pwm->resolution = 8;
  
  // Create metatable for PWM object
  luaL_newmetatable(L, "GPIO.PWM");
  
  // Add methods
  lua_pushcfunction(L, lua_gpio_pwm_start);
  lua_setfield(L, -2, "start");
  
  lua_pushcfunction(L, lua_gpio_pwm_change_duty_cycle);
  lua_setfield(L, -2, "ChangeDutyCycle");
  
  lua_pushcfunction(L, lua_gpio_pwm_change_frequency);
  lua_setfield(L, -2, "ChangeFrequency");
  
  lua_pushcfunction(L, lua_gpio_pwm_stop);
  lua_setfield(L, -2, "stop");
  
  lua_pushvalue(L, -1);
  lua_setfield(L, -2, "__index");
  
  lua_setmetatable(L, -2);
  
  return 1;
}

// pwm:start(duty_cycle)
int RpiGpioBindings::lua_gpio_pwm_start(lua_State *L)
{
  PWMData *pwm = (PWMData *)luaL_checkudata(L, 1, "GPIO.PWM");
  double duty_cycle = luaL_optnumber(L, 2, 0);
  
  // Convert 0-100 to 0-255
  int duty_value = (int)((duty_cycle / 100.0) * 255);
  ledcWrite(pwm->channel, duty_value);
  
  return 0;
}

// pwm:ChangeDutyCycle(duty_cycle)
int RpiGpioBindings::lua_gpio_pwm_change_duty_cycle(lua_State *L)
{
  PWMData *pwm = (PWMData *)luaL_checkudata(L, 1, "GPIO.PWM");
  double duty_cycle = luaL_checknumber(L, 2);
  
  // Convert 0-100 to 0-255
  int duty_value = (int)((duty_cycle / 100.0) * 255);
  ledcWrite(pwm->channel, duty_value);
  
  return 0;
}

// pwm:ChangeFrequency(frequency)
int RpiGpioBindings::lua_gpio_pwm_change_frequency(lua_State *L)
{
  PWMData *pwm = (PWMData *)luaL_checkudata(L, 1, "GPIO.PWM");
  double frequency = luaL_checknumber(L, 2);
  
  pwm->frequency = frequency;
  ledcSetup(pwm->channel, frequency, pwm->resolution);
  
  return 0;
}

// pwm:stop()
int RpiGpioBindings::lua_gpio_pwm_stop(lua_State *L)
{
  PWMData *pwm = (PWMData *)luaL_checkudata(L, 1, "GPIO.PWM");
  
  ledcWrite(pwm->channel, 0);
  
  return 0;
}
