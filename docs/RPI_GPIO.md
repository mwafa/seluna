# Raspberry Pi Style GPIO Module

Provides a Raspberry Pi (RPi.GPIO) style interface for GPIO control on ESP32.

## Quick Comparison

### Python RPi.GPIO vs Seluna GPIO

**Python:**

```python
import RPi.GPIO as GPIO

GPIO.setup(17, GPIO.OUT)
GPIO.output(17, GPIO.HIGH)
value = GPIO.input(27)

pwm = GPIO.PWM(17, 1000)
pwm.start(50)
pwm.ChangeDutyCycle(75)
GPIO.cleanup()
```

**Lua (Seluna):**

```lua
local GPIO = require("gpio")

GPIO.setup(17, GPIO.OUT)
GPIO.output(17, GPIO.HIGH)
local value = GPIO.input(27)

local pwm = GPIO.PWM(17, 1000)
pwm:start(50)
pwm:ChangeDutyCycle(75)
GPIO.cleanup()
```

## Module Reference

### Constants

```lua
GPIO.OUT           -- Output mode
GPIO.IN            -- Input mode
GPIO.IN_PULLUP     -- Input with pull-up
GPIO.IN_PULLDOWN   -- Input with pull-down

GPIO.HIGH          -- Logic high (1)
GPIO.LOW           -- Logic low (0)
```

### Functions

#### GPIO.setup(pin, mode)

Setup a GPIO pin mode.

```lua
GPIO.setup(2, GPIO.OUT)
GPIO.setup(4, GPIO.IN_PULLUP)
```

#### GPIO.output(pin, value)

Write to an output pin.

```lua
GPIO.output(2, GPIO.HIGH)
GPIO.output(2, true)   -- Boolean works too
GPIO.output(2, GPIO.LOW)
GPIO.output(2, false)
```

#### GPIO.input(pin)

Read from an input pin.

```lua
local state = GPIO.input(4)
if state == GPIO.HIGH then
  print("Pin is high")
end
```

#### GPIO.toggle(pin)

Toggle an output pin state.

```lua
GPIO.toggle(2)  -- HIGH -> LOW or LOW -> HIGH
```

#### GPIO.analog_read(pin)

Read analog value from ADC pin.

```lua
local value = GPIO.analog_read(34)  -- 0-4095
local voltage = (value / 4095.0) * 3.3
```

#### GPIO.PWM(pin, frequency, duty_cycle)

Create a PWM object (like RPi.GPIO.PWM).

```lua
local pwm = GPIO.PWM(2, 1000)  -- Pin 2, 1kHz
-- or
local pwm = GPIO.PWM(2, 1000, 50)  -- Start at 50% duty
```

**PWM Methods:**

```lua
pwm:start(duty_cycle)          -- Start PWM with duty cycle (0-100)
pwm:ChangeDutyCycle(duty)      -- Change duty cycle (0-100)
pwm:ChangeFrequency(freq)      -- Change frequency in Hz
pwm:stop()                     -- Stop PWM
```

#### GPIO.wait_for_edge(pin, state, timeout)

Wait for pin to reach a state.

```lua
-- Wait for pin to go HIGH (5 second timeout)
local success = GPIO.wait_for_edge(4, GPIO.HIGH, 5000)

-- Wait for button press
local pressed = GPIO.wait_for_edge(4, GPIO.LOW, 10000)
```

#### GPIO.sleep(seconds)

Delay in seconds (like time.sleep in Python).

```lua
GPIO.sleep(1)      -- 1 second
GPIO.sleep(0.5)    -- 500 milliseconds
GPIO.sleep(0.001)  -- 1 millisecond
```

#### GPIO.cleanup(pin)

Cleanup GPIO resources.

```lua
GPIO.cleanup()     -- Clean up all
GPIO.cleanup(2)    -- Clean up specific pin
```

## Examples

### Basic LED Blink

```lua
local GPIO = require("gpio")

local LED = 2

GPIO.setup(LED, GPIO.OUT)

-- Blink 10 times
for i = 1, 10 do
  GPIO.output(LED, GPIO.HIGH)
  GPIO.sleep(0.5)
  GPIO.output(LED, GPIO.LOW)
  GPIO.sleep(0.5)
end

GPIO.cleanup()
```

### Button and LED

```lua
local GPIO = require("gpio")

local LED = 2
local BUTTON = 4

GPIO.setup(LED, GPIO.OUT)
GPIO.setup(BUTTON, GPIO.IN_PULLUP)

-- Read button and control LED
while true do
  if GPIO.input(BUTTON) == GPIO.LOW then
    GPIO.output(LED, GPIO.HIGH)
  else
    GPIO.output(LED, GPIO.LOW)
  end
  GPIO.sleep(0.01)
end
```

### PWM Fade

```lua
local GPIO = require("gpio")

local LED = 2
local pwm = GPIO.PWM(LED, 1000)  -- 1kHz

pwm:start(0)

-- Fade in
for duty = 0, 100, 5 do
  pwm:ChangeDutyCycle(duty)
  GPIO.sleep(0.05)
end

-- Fade out
for duty = 100, 0, -5 do
  pwm:ChangeDutyCycle(duty)
  GPIO.sleep(0.05)
end

pwm:stop()
GPIO.cleanup()
```

### Object-Oriented Style (like gpiozero)

```lua
local GPIO = require("gpio")

-- LED class
local function LED(pin)
  local self = { pin = pin }
  GPIO.setup(pin, GPIO.OUT)

  function self:on()
    GPIO.output(self.pin, GPIO.HIGH)
  end

  function self:off()
    GPIO.output(self.pin, GPIO.LOW)
  end

  function self:toggle()
    GPIO.toggle(self.pin)
  end

  function self:blink(times, delay_sec)
    for i = 1, times do
      self:on()
      GPIO.sleep(delay_sec)
      self:off()
      GPIO.sleep(delay_sec)
    end
  end

  return self
end

-- Usage
local led = LED(2)
led:on()
GPIO.sleep(1)
led:blink(5, 0.5)
led:off()
```

### Traffic Light

```lua
local GPIO = require("gpio")

local RED, YELLOW, GREEN = 25, 26, 27

GPIO.setup(RED, GPIO.OUT)
GPIO.setup(YELLOW, GPIO.OUT)
GPIO.setup(GREEN, GPIO.OUT)

function traffic_light_cycle()
  GPIO.output(GREEN, true)
  GPIO.sleep(3)

  GPIO.output(GREEN, false)
  GPIO.output(YELLOW, true)
  GPIO.sleep(1)

  GPIO.output(YELLOW, false)
  GPIO.output(RED, true)
  GPIO.sleep(3)

  GPIO.output(RED, false)
end

-- Run cycles
for i = 1, 3 do
  traffic_light_cycle()
end

GPIO.cleanup()
```

## Differences from RPi.GPIO

### Similarities ✅

- Same function names: `setup()`, `output()`, `input()`
- Same PWM interface: `GPIO.PWM()`, `start()`, `ChangeDutyCycle()`
- Same constants: `GPIO.OUT`, `GPIO.HIGH`, etc.
- `cleanup()` function

### Differences 📝

1. **No board mode**: ESP32 uses direct GPIO numbers only

   ```lua
   -- No GPIO.setmode(GPIO.BCM) needed
   GPIO.setup(2, GPIO.OUT)  -- Direct GPIO number
   ```

2. **Boolean values work**: Can use `true`/`false` in addition to `HIGH`/`LOW`

   ```lua
   GPIO.output(2, true)   -- Works!
   GPIO.output(2, false)  -- Works!
   ```

3. **Additional features**:

   - `GPIO.toggle(pin)` - Toggle pin state
   - `GPIO.wait_for_edge()` - Wait for state change
   - `GPIO.analog_read()` - Read ADC values

4. **PWM duty cycle**: 0-100 scale (not 0-1 like some libraries)
   ```lua
   pwm:ChangeDutyCycle(50)  -- 50%, not 0.5
   ```

## Migration Guide

### From RPi.GPIO

```python
# Python
import RPi.GPIO as GPIO
GPIO.setmode(GPIO.BCM)
GPIO.setup(17, GPIO.OUT)
```

```lua
-- Lua (no setmode needed)
local GPIO = require("gpio")
GPIO.setup(17, GPIO.OUT)
```

### From gpiozero

```python
# Python
from gpiozero import LED, Button
led = LED(17)
button = Button(27)
```

```lua
-- Lua (create your own classes)
local GPIO = require("gpio")
local LED = function(pin) ... end
local led = LED(17)
```

## Tips

1. **Use `GPIO.sleep()` instead of `delay()`** for readability
2. **Boolean values are more readable** than HIGH/LOW
3. **Create classes** for reusable components (LED, Button, etc.)
4. **Always cleanup** when done: `GPIO.cleanup()`

## See Also

- [CPP_GPIO_BINDINGS.md](CPP_GPIO_BINDINGS.md) - C++ implementation details
- [INTELLISENSE.md](INTELLISENSE.md) - Autocomplete setup
- [ARCHITECTURE.md](ARCHITECTURE.md) - Project structure
