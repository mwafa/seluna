-- Main Lua script for Seluna
print("=== Seluna Main Script ===")
print("Lua version: " .. _VERSION)
print("")

-- Test GPIO module
print("Testing GPIO module...")
local GPIO = require("gpio")
print("GPIO.OUT = " .. GPIO.OUT)
print("")

-- Test I2C module
print("Testing I2C module...")
local I2C = require("i2c")
print("I2C module loaded: " .. type(I2C))
print("I2C.begin = " .. type(I2C.begin))
print("")

-- Simple LED blink
local LED = 2
print("Testing LED on pin " .. LED)
GPIO.setup(LED, GPIO.OUT)

print("Blink 3 times...")
for i = 1, 3 do
  GPIO.output(LED, GPIO.HIGH)
  GPIO.sleep(0.3)
  GPIO.output(LED, GPIO.LOW)
  GPIO.sleep(0.3)
end

print("\n=== Main script completed! ===")
