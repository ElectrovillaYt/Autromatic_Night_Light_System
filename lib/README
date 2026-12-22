
This directory is intended for project-specific private libraries. PlatformIO compiles libraries placed here into static libraries and links them into the firmware.

No private library is currently required for the automatic night-light firmware. The relay control is implemented directly in `src/main.cpp`.

## Relay Polarity Configuration

The firmware supports both active-low and active-high relay modules using:

```cpp
#define isActiveLow true
```

| Relay mode | Configure in `src/main.cpp` | Dark / light ON | Bright / light OFF |
| ---------- | --------------------------- | --------------- | ------------------ |
| Active-low | `#define isActiveLow true` | D2 LOW | D2 HIGH |
| Active-high | `#define isActiveLow false` | D2 HIGH | D2 LOW |

- Use active-low mode for relay input pins that activate at LOW/GND.
- Use active-high mode for relay input pins that activate at HIGH/5 V.
- Verify the relay module's trigger polarity before connecting or powering the load.
- Keep the 12 V supply ground connected to the Arduino Nano ground in a 12 V relay configuration.

If a private library is added, place each library in a separate directory:

```text
lib/
  your_library_name/
    src/
      your_library_name.cpp
      your_library_name.h
```

PlatformIO's Library Dependency Finder automatically identifies included libraries and their dependencies.

More information:
- https://docs.platformio.org/page/librarymanager/ldf.html
