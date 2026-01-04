# Seluna

A Lua-powered system for ESP32 with clean, modular architecture.

## Project Structure

```
luos/
├── include/
│   ├── config.h                    # Global configuration
│   ├── core/
│   │   └── LuaRunner.h             # Lua interpreter wrapper
│   └── filesystem/
│       └── FileSystemManager.h     # SPIFFS file operations
├── src/
│   ├── main.cpp                    # Application entry point
│   ├── core/
│   │   └── LuaRunner.cpp
│   └── filesystem/
│       └── FileSystemManager.cpp
├── data/                           # Files uploaded to SPIFFS
│   ├── main.lua                    # Main Lua script
│   └── lib/                        # Lua modules
└── lib/
    └── lua/                        # Lua 5.4 source
```

## Features

- ✅ Clean separation of concerns (Core, FileSystem, Config)
- ✅ Lua 5.4 interpreter integration
- ✅ Custom `require()` loader for SPIFFS modules
- ✅ File system manager for easy file operations
- ✅ **GPIO bindings** - Control hardware dari Lua
- ✅ Configurable via config.h
- ✅ Debug macros for development
- ✅ Module search paths: `/`, `/lib/`, `/modules/`

## Quick Start

### 1. Write Lua Scripts

**data/main.lua:**

```lua
print("Hello from Lua!")

-- Blink LED example
pinMode(2, OUTPUT)
for i = 1, 5 do
    digitalWrite(2, HIGH)
    delay(500)
    digitalWrite(2, LOW)
    delay(500)
end
```

**data/lib/helper.lua:**

```lua
local M = {}
function M.greet(name)
    print("Hello, " .. name .. "!")
end
return M
```

### 2. Build & Upload

```bash
# Upload filesystem
pio run --target uploadfs

# Upload code
pio run --target upload

# Monitor
pio device monitor
```

## Configuration

Edit [include/config.h](include/config.h):

```cpp
#define SERIAL_BAUD_RATE 115200
#define LUA_MAIN_SCRIPT "/main.lua"
#define DEBUG_ENABLED true
```

## API Reference

### LuaRunner

```cpp
LuaRunner runner;
runner.init();                      // Initialize
runner.executeFile("/script.lua");  // Load & run
runner.cleanup();                   // Clean up
```

### FileSystemManager

```cpp
FileSystemManager::init();
FileSystemManager::readFile("/file");
FileSystemManager::writeFile("/file", "content");
FileSystemManager::listFiles("/");
```

### GPIO Functions (Lua)

```lua
-- Digital I/O
pinMode(2, OUTPUT)
digitalWrite(2, HIGH)
value = digitalRead(4)

-- Analog I/O
value = analogRead(34)

-- PWM
ledcSetup(0, 5000, 8)
ledcAttachPin(2, 0)
ledcWrite(0, 128)

-- Timing
delay(1000)
time = millis()
```

See [docs/GPIO_BINDINGS.md](docs/GPIO_BINDINGS.md) for complete GPIO documentation.

## Examples

Check [data/examples/](data/examples/) for sample Lua scripts:

- [blink.lua](data/examples/blink.lua) - Basic LED blink
- [button.lua](data/examples/button.lua) - Button input with debounce
- [pwm_fade.lua](data/examples/pwm_fade.lua) - PWM LED fade effect
- [analog_read.lua](data/examples/analog_read.lua) - Read analog sensor

## Architecture

- **Core**: Business logic (Lua interpreter)
- **FileSystem**: File I/O abstraction
- **Config**: Centralized settings
- **Modular**: Clear component responsibilities

## Requirements

- ESP32 development board
- PlatformIO

## License

MIT
