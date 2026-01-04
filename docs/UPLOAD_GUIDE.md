# Upload Guide - Seluna

Panduan lengkap untuk upload firmware dan filesystem ke ESP32.

## Prerequisites

- ESP32 board terhubung ke komputer
- PlatformIO terinstall
- Driver USB-Serial terinstall (CH340, CP2102, dll)

## Partition Table

Partition table sudah dikonfigurasi untuk ESP32 4MB Flash:

```csv
# Name,   Type, SubType, Offset,  Size
nvs,      data, nvs,     0x9000,  0x5000    # 20KB
otadata,  data, ota,     0xe000,  0x2000    # 8KB
app0,     app,  ota_0,   0x10000, 0x140000  # 1.25MB
app1,     app,  ota_1,   0x150000,0x140000  # 1.25MB
spiffs,   data, spiffs,  0x290000,0x160000  # 1.375MB
```

**Total: ~3.9MB dari 4MB flash**

## Upload Commands

### 1. Upload Firmware

Upload kode C++/Arduino ke ESP32:

```bash
pio run --target upload --environment esp32dev
```

atau shortcut:

```bash
pio run -t upload -e esp32dev
```

**Output sukses:**

```
Flash: [====      ]  37.1% (used 486609 bytes from 1310720 bytes)
[SUCCESS] Took X.XX seconds
```

### 2. Upload Filesystem

Upload file-file dari folder `data/` ke SPIFFS:

```bash
pio run --target uploadfs --environment esp32dev
```

atau shortcut:

```bash
pio run -t uploadfs -e esp32dev
```

**Output sukses:**

```
Building FS image from 'data' directory
/main.lua
/second.lua
/lib/helper.lua
[SUCCESS] Took X.XX seconds
```

### 3. Build Filesystem (tanpa upload)

Hanya build SPIFFS image tanpa upload:

```bash
pio run --target buildfs --environment esp32dev
```

### 4. Monitor Serial

Lihat output serial dari ESP32:

```bash
pio device monitor --baud 115200
```

dengan exception decoder:

```bash
pio device monitor --baud 115200 --filter esp32_exception_decoder
```

## Complete Workflow

Upload firmware dan filesystem sekaligus:

```bash
# 1. Build firmware
pio run -e esp32dev

# 2. Upload firmware
pio run -t upload -e esp32dev

# 3. Upload filesystem
pio run -t uploadfs -e esp32dev

# 4. Monitor output
pio device monitor --baud 115200
```

atau dalam satu baris:

```bash
pio run -t upload -e esp32dev && pio run -t uploadfs -e esp32dev && pio device monitor --baud 115200
```

## File Structure

Struktur file yang akan diupload ke SPIFFS:

```
data/
├── main.lua          -> /main.lua (di SPIFFS)
├── second.lua        -> /second.lua
├── lib/
│   └── helper.lua    -> /lib/helper.lua
└── examples/
    ├── blink.lua     -> /examples/blink.lua
    ├── button.lua    -> /examples/button.lua
    ├── pwm_fade.lua  -> /examples/pwm_fade.lua
    └── analog_read.lua
```

## Troubleshooting

### Error: "File will not fit in flash"

**Problem:** SPIFFS partition terlalu besar

**Solution:**

1. Check partition size di `partitions.csv`
2. Reduce SPIFFS size atau hapus file yang tidak perlu
3. Gunakan compression

### Error: "Serial port not found"

**Problem:** ESP32 tidak terdeteksi

**Solution:**

1. Check koneksi USB
2. Install driver USB-Serial
3. Check permissions: `ls -l /dev/cu.usbserial*`
4. Specify port manual:
   ```bash
   pio run -t upload -e esp32dev --upload-port /dev/cu.usbserial-0001
   ```

### Error: "A fatal error occurred"

**Problem:** Upload gagal

**Solution:**

1. Hold BOOT button saat upload
2. Reset ESP32
3. Lower upload speed di `platformio.ini`:
   ```ini
   upload_speed = 460800
   ```

### Error: "Core dump partition not found"

**Warning:** Ini hanya warning, bisa diabaikan

**Solution (optional):**
Tambahkan coredump partition di `partitions.csv`:

```csv
coredump, data, coredump, 0x3F0000, 0x10000
```

### Lua Script Error

**Problem:** Script tidak berjalan

**Solution:**

1. Check syntax dengan: `lua data/main.lua`
2. Monitor output: `pio device monitor`
3. Check file path di SPIFFS
4. Verify filesystem upload sukses

## Expected Output

Output yang benar saat boot:

```
=== Seluna - Lua on ESP32 ===
SPIFFS mounted successfully
Total space: 1318001 bytes
Used space: 2510 bytes

Files in /:
  main.lua (915 bytes)
  second.lua (195 bytes)
  helper.lua (253 bytes)

Custom SPIFFS loader registered
GPIO bindings registered
Lua interpreter initialized

Executing /main.lua...
Loaded Lua script: /main.lua (915 bytes)
Running Lua script...
=== Seluna Main Script ===
Lua version: Lua 5.4

[... output dari script ...]

=== Main script completed! ===
Lua script executed successfully

=== Setup Complete ===
```

## Tips

1. **Auto Upload:** Gunakan PlatformIO IDE task untuk upload dengan satu klik
2. **Monitor Auto:** Monitor akan auto-restart setelah upload
3. **Erase Flash:** Jika ada masalah, erase flash:
   ```bash
   pio run -t erase -e esp32dev
   ```
4. **Clean Build:** Untuk clean build:
   ```bash
   pio run -t clean -e esp32dev
   ```

## Memory Usage

Current build stats:

- **RAM:** 7.2% (23.5KB / 320KB)
- **Flash:** 37.1% (486KB / 1.3MB per partition)
- **SPIFFS:** 0.2% (2.5KB / 1.375MB)

Masih banyak space tersisa untuk development! 🎉

## Quick Reference

| Command               | Description            |
| --------------------- | ---------------------- |
| `pio run`             | Build firmware         |
| `pio run -t upload`   | Upload firmware        |
| `pio run -t uploadfs` | Upload filesystem      |
| `pio run -t buildfs`  | Build filesystem image |
| `pio device monitor`  | Serial monitor         |
| `pio run -t clean`    | Clean build            |
| `pio run -t erase`    | Erase flash            |

## Next Steps

1. Edit Lua scripts di `data/`
2. Upload filesystem: `pio run -t uploadfs`
3. Monitor: `pio device monitor`
4. Iterate! 🚀
