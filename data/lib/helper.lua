-- Helper module example
local M = {}

function M.greet(name)
  print("Hello, " .. name .. "!")
end

function M.add(a, b)
  return a + b
end

function M.printInfo()
  print("Helper module v1.0")
  print("Functions: greet, add, printInfo")
end

return M
