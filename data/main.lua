-- Main Lua script for Seluna
print("=== Seluna Main Script ===")
print("Lua version: " .. _VERSION)

-- Example: Load a helper module
-- local helper = require("helper")
-- helper.greet("World")

print("Main script completed!")
print("")


-- Test loop
for i = 1, 5 do
  print("Count: " .. i)
end

-- Function to add two numbers
function add(a, b)
  return a + b
end

local a = 10
local b = 20
local result = add(a, b)
print("The sum of " .. a .. " and " .. b .. " is: " .. result)
print("")

-- Table example
local person = { name = "Alice", age = 30 }
print("Name: " .. person.name)
print("Age: " .. person.age)
print("")

-- Conditional example
local number = 15
if number % 2 == 0 then
  print(number .. " is even.")
else
  print(number .. " is odd.")
end
print("")

-- Loop through a table
local fruits = { "Apple", "Banana", "Cherry" }
for index, fruit in ipairs(fruits) do
  print("Fruit " .. index .. ": " .. fruit)
end
print("")


-- testing second.lua
local second = require("second")
print("second.lua executed successfully.")
for k, v in pairs(second) do
  print(k .. ": " .. v)
end

-- End of script
print("Lua script execution completed.")
