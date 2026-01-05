---@meta

---I2C communication module
---@class I2C
I2C = {}

---Initialize I2C bus
---@param sda? number SDA pin (default 21)
---@param scl? number SCL pin (default 22)
---@param frequency? number Frequency in Hz (default 100000)
---@return boolean success True if successful
function I2C.begin(sda, scl, frequency) end

---Write data to I2C device
---@param address number Device I2C address
---@param data number|string Data to write (byte or string)
---@return boolean success True if successful
function I2C.write(address, data) end

---Read data from I2C device
---@param address number Device I2C address
---@param length number Number of bytes to read
---@return string data Data read from device
function I2C.read(address, length) end

---Write to device register
---@param address number Device I2C address
---@param register number Register address
---@param data number Data byte to write
---@return boolean success True if successful
function I2C.writeReg(address, register, data) end

---Read from device register
---@param address number Device I2C address
---@param register number Register address
---@param length number Number of bytes to read
---@return string data Data read from register
function I2C.readReg(address, register, length) end

---Scan I2C bus for devices
---@return table addresses List of device addresses found
function I2C.scan() end

return I2C
