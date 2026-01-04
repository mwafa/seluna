print("Run second.lua")

local M = {}

M.status = "success"
M.message = "second.lua executed successfully"

function M.greet(name)
  print("Hello from second.lua, " .. name .. "!")
end

return M
