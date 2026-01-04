-- Main Lua script for Seluna
print("=== Seluna Main Script ===")
print("Lua version: " .. _VERSION)
print("")

-- Test basic operations
for i = 1, 3 do
  print("Count: " .. i)
end
print("")

-- Function example
function add(a, b)
  return a + b
end

local result = add(10, 20)
print("10 + 20 = " .. result)
print("")

-- Table example
local person = { name = "Alice", age = 30 }
print("Name: " .. person.name)
print("Age: " .. person.age)
print("")

-- Test require with second.lua
print("Loading second.lua module...")
local second = require("second")
print("Status: " .. second.status)
print("Message: " .. second.message)
second.greet("Seluna")
print("")

-- Test require with helper.lua from lib/
print("Loading helper module...")
local helper = require("helper")
helper.printInfo()
helper.greet("World")
local sum = helper.add(5, 7)
print("5 + 7 = " .. sum)
print("")

print("=== Main script completed! ===")

local LED_BUILTIN = 2 -- Assuming built-in LED is on pin 2

for i = 1, 5 do
  print("Final Count: " .. i)

  delay(1000) -- Simulate some delay
  pinMode(LED_BUILTIN, OUTPUT)
  digitalWrite(LED_BUILTIN, HIGH)
  delay(1000)
  digitalWrite(LED_BUILTIN, LOW)
end
