---@meta

---Raspberry Pi style GPIO module (C++ implementation)
---@class GPIO
GPIO = {}

---GPIO mode constants
GPIO.OUT = 1
GPIO.IN = 2
GPIO.HIGH = 1
GPIO.LOW = 0

---Setup a GPIO pin with mode
---@param pin number Pin number
---@param mode number GPIO.OUT or GPIO.IN
function GPIO.setup(pin, mode) end

---Set GPIO pin output value
---@param pin number Pin number
---@param value number|boolean GPIO.HIGH/GPIO.LOW or true/false
function GPIO.output(pin, value) end

---Read GPIO pin input value
---@param pin number Pin number
---@return number value GPIO.HIGH or GPIO.LOW
function GPIO.input(pin) end

---Toggle GPIO pin state
---@param pin number Pin number
function GPIO.toggle(pin) end

---Sleep for specified seconds
---@param seconds number Number of seconds (can be decimal)
function GPIO.sleep(seconds) end

---PWM object class
---@class PWM
local PWM = {}

---Start PWM with duty cycle
---@param duty_cycle number Duty cycle 0-100
function PWM:start(duty_cycle) end

---Change PWM duty cycle
---@param duty_cycle number Duty cycle 0-100
function PWM:ChangeDutyCycle(duty_cycle) end

---Change PWM frequency
---@param frequency number Frequency in Hz
function PWM:ChangeFrequency(frequency) end

---Stop PWM
function PWM:stop() end

---Create new PWM object
---@param pin number Pin number
---@param frequency number Frequency in Hz
---@return PWM pwm PWM object
function GPIO.PWM(pin, frequency) end

return GPIO
