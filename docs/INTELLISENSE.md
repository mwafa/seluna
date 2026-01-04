# IntelliSense Setup for Seluna

This guide shows how to enable autocompletion for the Raspberry Pi style GPIO module in Lua scripts.

## Prerequisites

Install the **Lua Language Server** extension in VS Code:

1. Open VS Code
2. Press `Cmd+Shift+X` (macOS) or `Ctrl+Shift+X` (Windows/Linux)
3. Search for "Lua" by sumneko
4. Click Install

Or install via command:

```bash
code --install-extension sumneko.lua
```

## What's Configured

The project includes IntelliSense configuration for the Raspberry Pi style GPIO module:

### GPIO Module Functions

- `GPIO.setup(pin, mode)` - Setup GPIO pin mode
- `GPIO.output(pin, value)` - Set output value
- `GPIO.input(pin)` - Read input value
- `GPIO.toggle(pin)` - Toggle pin state
- `GPIO.PWM(pin, frequency)` - Create PWM object
- `GPIO.sleep(seconds)` - Sleep for seconds

### PWM Methods

- `pwm:start(duty_cycle)` - Start PWM
- `pwm:ChangeDutyCycle(duty)` - Change duty cycle
- `pwm:ChangeFrequency(freq)` - Change frequency
- `pwm:stop()` - Stop PWM

### Constants

- `GPIO.OUT`, `GPIO.IN`
- `GPIO.HIGH`, `GPIO.LOW`

## How to Use

1. **Open any .lua file** in the `data/` folder
2. **Start typing** (e.g., `GPIO.`)
3. **See suggestions** appear automatically
4. **Press Tab or Enter** to autocomplete

### Example

Type `GPIO.` and you'll see:

```
GPIO.setup(pin, mode)
GPIO.output(pin, value)
GPIO.input(pin)
GPIO.PWM(pin, frequency)
...
```

With parameter hints showing:

- `pin: number` - GPIO pin number
- `mode: number` - Pin mode (GPIO.OUT, GPIO.IN)

## Type Hints

When you hover over a function, you'll see:

```lua
GPIO.setup(pin: number, mode: number)
Setup a GPIO pin with mode
```

When you type the function, parameter hints appear:

```lua
GPIO.setup(█, GPIO.OUT)
           ^
           pin: number - GPIO pin number
```

## Configuration Files

The following files enable IntelliSense:

- **`.vscode/settings.json`** - VS Code Lua settings
- **`.vscode/extensions.json`** - Recommended extensions
- **`data/.luarc.json`** - Lua Language Server config
- **`data/.luarc.d/gpio.lua`** - GPIO type definitions

## Customization

### Add New Bindings

To add autocomplete for new C functions:

1. Edit `data/.luarc.d/gpio.lua`
2. Add function definition with annotations:

```lua
--- Your function description
---@param param1 number Description of param1
---@param param2 string Description of param2
---@return boolean success Description of return value
function yourFunction(param1, param2) end
```

3. No need to add to globals - the GPIO module is loaded via `require()`

### Disable Warnings

If you see warnings about undefined globals, they're already disabled in the config. If needed, add more in `.luarc.json`:

```json
"diagnostics.disable": [
  "undefined-global",
  "lowercase-global"
]
```

## Troubleshooting

### Autocomplete not working?

1. **Install Lua extension** (see Prerequisites above)
2. **Reload VS Code**: `Cmd+Shift+P` → "Reload Window"
3. **Check extension is active**: Look for "Lua" in status bar
4. **Verify files exist**:
   ```bash
   ls -la .vscode/settings.json
   ls -la data/.luarc.json
   ls -la data/.luarc.d/gpio.lua
   ```

### Wrong suggestions?

1. Clear Lua cache: `Cmd+Shift+P` → "Lua: Clear cache"
2. Restart VS Code

### Parameter hints not showing?

Enable in settings:

```json
"Lua.hint.enable": true,
"Lua.hint.paramName": "All"
```

## Features You Get

✅ **Function autocomplete** - Type `pin` to see all pinMode variations
✅ **Parameter hints** - See parameter names and types as you type
✅ **Hover documentation** - Hover over functions to see descriptions
✅ **Constant autocomplete** - Type `IN` to see INPUT, INPUT_PULLUP, etc.
✅ **Error detection** - Wrong parameter types will be highlighted
✅ **Go to definition** - Cmd+Click on functions to see definitions

## Example Usage

```lua
-- Load GPIO module
local GPIO = require("gpio")

-- Type 'GPIO.' and see all functions
GPIO.setup(2, GPIO.OUT)  -- Hover to see: "Setup a GPIO pin with mode"
           ^
           Parameter hint shows: pin: number, mode: number

-- Type 'GPIO.' and see constants
GPIO.output(2, GPIO.HIGH)
               ^
               Autocomplete: GPIO.HIGH, GPIO.LOW, GPIO.OUT, GPIO.IN

-- PWM object methods
local pwm = GPIO.PWM(2, 1000)
pwm:start(50)  -- Method autocomplete works!
    ^
    Autocomplete: start, ChangeDutyCycle, ChangeFrequency, stop
```

## Advanced: Custom Modules

For your own Lua modules with autocomplete:

1. Create `data/.luarc.d/mymodule.lua`:

```lua
---@meta

---@class MyModule
local M = {}

---@param name string User name
---@return string greeting Greeting message
function M.greet(name) end

return M
```

2. In your code, autocomplete works:

```lua
local mymod = require("mymodule")
mymod.greet("World")  -- Autocomplete and hints!
      ^
```

## Summary

With this setup, you get full IntelliSense for the Raspberry Pi style GPIO module:

- ✅ Module function autocomplete (`GPIO.setup`, `GPIO.output`, etc.)
- ✅ PWM object method autocomplete (`pwm:start`, `pwm:ChangeDutyCycle`, etc.)
- ✅ Constants autocomplete (`GPIO.OUT`, `GPIO.HIGH`, etc.)
- ✅ Type hints for all parameters
- ✅ Documentation on hover
- ✅ Error detection

Just install the Lua extension and start coding! 🚀
