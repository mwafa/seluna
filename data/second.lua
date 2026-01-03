print("Run second.lua")

local helper = require("lib.helper")
helper.printInfo()
return {
  status = "success",
  message = "second.lua executed successfully"
}
