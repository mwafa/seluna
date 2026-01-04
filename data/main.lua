-- Main Lua script for Seluna
print("=== Seluna Main Script ===")
print("Lua version: " .. _VERSION)
print("")

-- Test C++ GPIO module
print("Testing C++ GPIO module...")
local GPIO = require("gpio")

print("GPIO module type: " .. type(GPIO))
print("GPIO.setup: " .. type(GPIO.setup))
print("GPIO.OUT: " .. GPIO.OUT)
print("GPIO.HIGH: " .. GPIO.HIGH)
print("")

-- Simple LED test
local LED = 2
print("Testing LED on pin " .. LED)
GPIO.setup(LED, GPIO.OUT)

print("Blink 5 times...")
for i = 1, 5 do
  print("Blink " .. i)
  GPIO.output(LED, GPIO.HIGH)
  GPIO.sleep(0.5)
  GPIO.output(LED, GPIO.LOW)
  GPIO.sleep(0.5)
end
print("")

print("=== Main script completed! ===")
