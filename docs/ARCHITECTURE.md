# Struktur Kode Seluna

## Overview

Proyek Seluna menggunakan arsitektur modular dengan pemisahan concern yang jelas.

## Struktur Direktori

```
seluna/
├── include/              # Header files
│   ├── config.h          # Konfigurasi global
│   ├── core/             # Core functionality
│   │   └── LuaRunner.h   # Wrapper Lua interpreter
│   ├── filesystem/       # File system operations
│   │   └── FileSystemManager.h
│   └── bindings/         # GPIO bindings
│       └── RpiGpioBindings.h
│
├── src/                  # Source files
│   ├── main.cpp          # Entry point
│   ├── core/
│   │   └── LuaRunner.cpp
│   ├── filesystem/
│   │   └── FileSystemManager.cpp
│   └── bindings/
│       └── RpiGpioBindings.cpp
│
├── data/                 # SPIFFS filesystem
│   ├── main.lua          # Main Lua script
│   └── lib/              # Lua modules
│       └── helper.lua    # Example module
│
└── lib/                  # Libraries
    └── lua/              # Lua 5.4 source
```

## Komponen Utama

### 1. Core (`core/`)

Berisi logika bisnis utama aplikasi.

**LuaRunner**

- Mengelola Lua interpreter
- Load dan execute script
- Custom require() loader untuk SPIFFS
- Register GPIO bindings (Raspberry Pi style)
- Path search: `/`, `/lib/`, `/modules/`

### 2. FileSystem (`filesystem/`)

Abstraksi operasi file sistem.

**FileSystemManager**

- Mount/unmount SPIFFS
- Read/write files
- Check file existence
- List directory contents
- Static class untuk akses global

### 3. Bindings (`bindings/`)

GPIO control dengan Raspberry Pi style API (implementasi C++).

**RpiGpioBindings**

- Raspberry Pi style GPIO functions (setup, output, input, toggle)
- PWM objects dengan Lua userdata
- Boolean value support
- Automatic PWM channel management
- Direct ESP32 hardware access via Arduino API

### 4. Config (`config.h`)

Konfigurasi terpusat untuk seluruh aplikasi.

**Settings:**

- `SERIAL_BAUD_RATE` - Baud rate serial
- `FS_FORMAT_ON_FAIL` - Auto format filesystem
- `LUA_MAIN_SCRIPT` - Path script utama
- `LUA_AUTO_CLEANUP` - Auto cleanup setelah run
- `DEBUG_ENABLED` - Enable/disable debug output

**Debug Macros:**

- `DEBUG_PRINT(x)` - Print tanpa newline
- `DEBUG_PRINTLN(x)` - Print dengan newline
- `DEBUG_PRINTF(fmt, ...)` - Formatted print

## Alur Eksekusi

```├─> Setup custom require() loader
   │   └─> Register RpiGpioBindings
1. main.cpp::setup()
   │
   ├─> FileSystemManager::init()
   │   └─> Mount SPIFFS
   │
   ├─> FileSystemManager::listFiles()  [DEBUG]
   │   └─> List semua files
   │
   ├─> LuaRunner::init()
   │   ├─> Buat Lua state
   │   ├─> Load standard libraries
   │   └─> Setup custom require() loader
   │
   ├─> LuaRunner::executeFile("/main.lua")
   │   ├─> FileSystemManager::readFile()
   │   ├─> Load script to memory
   │   └─> Execute script
   │
   └─> LuaRunner::cleanup()  [OPTIONAL]
       └─> Close Lua state

2. main.cpp::loop()
   └─> Your periodic tasks
```

## Custom Require Loader

Lua scripts dapat menggunakan `require()` untuk load modul lain:

```lua
-- main.lua
local helper = require("helper")  -- Cari di multiple paths
helper.greet("World")
```

**Search Paths:**

1. `/modulename.lua`
2. `/lib/modulename.lua`
3. `/modules/modulename.lua`
4. `modulename` (exact path)

## Best Practices

### 1. Separation of Concerns

- **Core**: Logika bisnis murni
- **FileSystem**: I/O operations
- **Main**: Orchestration saja

### 2. Configuration

- Semua konstanta di `config.h`
- Gunakan macros untuk conditional compilation
- Debug output bisa di-toggle

### 3. Error Handling

- Check return values
- Print error messages
- Graceful degradation

### 4. Memory Management

- Cleanup resources saat tidak dipakai
- `LUA_AUTO_CLEANUP` untuk auto cleanup
- Monitor memory usage

## Extending

### Menambah Module Baru

1. Buat header di `include/namamodule/`
2. Buat implementation di `src/namamodule/`
3. Update main.cpp untuk menggunakan module
4. Tambahkan config di `config.h` jika perlu

### Menambah Lua Function Binding

Di `LuaRunner.cpp`, tambahkan di `init()`:

```cpp
// Custom C function
static int my_function(lua_State *L) {
    // Implementation
    return 1; // Number of return values
}

// Register di Lua
lua_register((lua_State *)L, "myFunction", my_function);
```

## Tips Development

1. **Debug**: Set `DEBUG_ENABLED true` di config.h
2. **Monitor**: Gunakan `pio device monitor` untuk lihat output
3. **Upload FS**: `pio run --target uploadfs` untuk upload data/
4. **Clean Build**: `pio run --target clean` jika ada masalah

## Contoh Penggunaan

### Basic Script

```lua
-- data/main.lua
print("Hello from Lua!")
print("Version: " .. _VERSION)
```

### Dengan Module

```lua
-- data/main.lua
local helper = require("helper")
helper.printInfo()
local result = helper.add(10, 20)
print("Result: " .. result)
```

### Module Definition

```lua
-- data/lib/helper.lua
local M = {}

function M.add(a, b)
    return a + b
end

function M.printInfo()
    print("Helper v1.0")
end

return M
```

## Testing

### Native Lua Testing

```bash
# Install Lua
brew install lua

# Test script
lua data/main.lua

# Test dengan module path
lua -e "package.path='data/?.lua;data/lib/?.lua;'..package.path" data/main.lua
```

### Unit Testing

Bisa ditambahkan PlatformIO native testing untuk test C++ code.

## Memory Usage

Current build:

- RAM: ~7% (23KB / 320KB)
- Flash: ~18% (470KB / 2.5MB)

Masih banyak space untuk pengembangan!
