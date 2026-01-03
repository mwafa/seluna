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
- ✅ Configurable via config.h
- ✅ Debug macros for development
- ✅ Module search paths: `/`, `/lib/`, `/modules/`

## Quick Start

### 1. Write Lua Scripts

**data/main.lua:**

```lua
print("Hello from Lua!")
local helper = require("helper")
helper.greet("World")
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
