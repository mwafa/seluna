# GPIO Bindings untuk Seluna

Dokumentasi lengkap untuk GPIO bindings yang tersedia di Lua.

## Digital I/O

### pinMode(pin, mode)

Set mode untuk pin GPIO.

**Parameters:**

- `pin` (number): Nomor GPIO pin
- `mode` (number): Mode pin (INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN)

**Example:**

```lua
pinMode(2, OUTPUT)
pinMode(4, INPUT_PULLUP)
```

### digitalWrite(pin, value)

Tulis nilai digital ke pin.

**Parameters:**

- `pin` (number): Nomor GPIO pin
- `value` (number): HIGH (1) atau LOW (0)

**Example:**

```lua
digitalWrite(2, HIGH)
digitalWrite(2, LOW)
```

### digitalRead(pin)

Baca nilai digital dari pin.

**Parameters:**

- `pin` (number): Nomor GPIO pin

**Returns:**

- (number): HIGH atau LOW

**Example:**

```lua
local state = digitalRead(4)
if state == HIGH then
    print("Button pressed")
end
```

## Analog I/O

### analogRead(pin)

Baca nilai analog dari ADC pin.

**Parameters:**

- `pin` (number): Nomor ADC pin (34-39 untuk ESP32)

**Returns:**

- (number): Nilai 0-4095 (12-bit resolution)

**Example:**

```lua
local value = analogRead(34)
local voltage = (value / 4095.0) * 3.3
print("Voltage: " .. voltage .. "V")
```

### analogWrite(pin, value)

Tulis nilai analog (PWM) ke pin.

**Parameters:**

- `pin` (number): Nomor GPIO pin
- `value` (number): Duty cycle 0-255

**Example:**

```lua
analogWrite(2, 128)  -- 50% duty cycle
```

## PWM (LEDC)

### ledcSetup(channel, freq, resolution)

Setup PWM channel.

**Parameters:**

- `channel` (number): Channel number (0-15)
- `freq` (number): Frequency in Hz
- `resolution` (number): Resolution in bits (1-16)

**Returns:**

- (number): Actual frequency

**Example:**

```lua
ledcSetup(0, 5000, 8)  -- Channel 0, 5kHz, 8-bit
```

### ledcAttachPin(pin, channel)

Attach pin ke PWM channel.

**Parameters:**

- `pin` (number): Nomor GPIO pin
- `channel` (number): Channel number

**Example:**

```lua
ledcAttachPin(2, 0)  -- Attach pin 2 to channel 0
```

### ledcWrite(channel, duty)

Tulis duty cycle ke PWM channel.

**Parameters:**

- `channel` (number): Channel number
- `duty` (number): Duty cycle (0 sampai 2^resolution-1)

**Example:**

```lua
-- Untuk 8-bit resolution (0-255)
ledcWrite(0, 128)  -- 50% duty cycle
ledcWrite(0, 255)  -- 100% duty cycle
```

## Timing Functions

### delay(ms)

Delay dalam milliseconds.

**Parameters:**

- `ms` (number): Waktu delay dalam milliseconds

**Example:**

```lua
delay(1000)  -- Delay 1 second
```

### delayMicroseconds(us)

Delay dalam microseconds.

**Parameters:**

- `us` (number): Waktu delay dalam microseconds

**Example:**

```lua
delayMicroseconds(100)  -- Delay 100 microseconds
```

### millis()

Dapatkan waktu sejak startup dalam milliseconds.

**Returns:**

- (number): Milliseconds sejak startup

**Example:**

```lua
local start = millis()
-- do something
local elapsed = millis() - start
print("Elapsed: " .. elapsed .. "ms")
```

### micros()

Dapatkan waktu sejak startup dalam microseconds.

**Returns:**

- (number): Microseconds sejak startup

**Example:**

```lua
local start = micros()
-- do something
local elapsed = micros() - start
print("Elapsed: " .. elapsed .. "us")
```

## Constants

### Pin Modes

- `INPUT` - Input tanpa pull resistor
- `OUTPUT` - Output mode
- `INPUT_PULLUP` - Input dengan internal pull-up
- `INPUT_PULLDOWN` - Input dengan internal pull-down

### Digital Levels

- `HIGH` - Logic high (1)
- `LOW` - Logic low (0)

## Contoh Lengkap

### Blink LED

```lua
local LED_PIN = 2

pinMode(LED_PIN, OUTPUT)

for i = 1, 10 do
    digitalWrite(LED_PIN, HIGH)
    delay(500)
    digitalWrite(LED_PIN, LOW)
    delay(500)
end
```

### Button dengan Debounce

```lua
local BUTTON_PIN = 4
local LED_PIN = 2

pinMode(BUTTON_PIN, INPUT_PULLUP)
pinMode(LED_PIN, OUTPUT)

local lastState = HIGH
local ledState = LOW

while true do
    local state = digitalRead(BUTTON_PIN)

    if state == LOW and lastState == HIGH then
        ledState = (ledState == LOW) and HIGH or LOW
        digitalWrite(LED_PIN, ledState)
        delay(50)  -- Debounce
    end

    lastState = state
    delay(10)
end
```

### PWM Fade

```lua
local LED_PIN = 2
local channel = 0

ledcSetup(channel, 5000, 8)
ledcAttachPin(LED_PIN, channel)

-- Fade in
for duty = 0, 255, 5 do
    ledcWrite(channel, duty)
    delay(20)
end

-- Fade out
for duty = 255, 0, -5 do
    ledcWrite(channel, duty)
    delay(20)
end
```

## Pin Reference ESP32

### GPIO yang Aman Digunakan

- GPIO 2, 4, 5, 12-19, 21-23, 25-27, 32-33

### ADC Pins (Analog Input)

- ADC1: GPIO 32-39
- ADC2: GPIO 0, 2, 4, 12-15, 25-27 (tidak bisa dipakai jika WiFi aktif)

### PWM

- Semua GPIO output bisa dipakai untuk PWM via LEDC
- 16 channel tersedia (0-15)

### Pin yang Sebaiknya Dihindari

- GPIO 0: Boot mode select
- GPIO 6-11: Connected to flash
- GPIO 34-39: Input only, tidak ada internal pull-up/down

## Tips

1. **Debouncing**: Selalu tambahkan delay untuk button input
2. **PWM**: Gunakan LEDC untuk PWM yang smooth, hindari analogWrite untuk aplikasi presisi
3. **ADC**: ADC2 tidak bisa dipakai saat WiFi aktif
4. **Power**: Pin GPIO maksimal 40mA, gunakan transistor/relay untuk beban besar

## Troubleshooting

**LED tidak menyala:**

- Cek koneksi hardware
- Pastikan pinMode sudah di-set ke OUTPUT
- Cek pin number sudah benar

**Button tidak berfungsi:**

- Gunakan INPUT_PULLUP atau external pull-up resistor
- Tambahkan debounce delay
- Cek koneksi hardware

**PWM tidak smooth:**

- Tingkatkan frequency (>1kHz)
- Tingkatkan resolution (minimal 8-bit)
- Gunakan ledcWrite, bukan analogWrite
