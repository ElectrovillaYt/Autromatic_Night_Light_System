
This directory is intended for PlatformIO Test Runner and project tests.

## Relay Polarity Tests

The firmware in `src/main.cpp` supports both relay trigger modes through:

```cpp
#define isActiveLow true
```

Set `isActiveLow true` for an active-low relay or `false` for an active-high relay.

| Relay mode | `isActiveLow` | Dark (`brightness <= 120`) | Bright (`brightness >= 200`) | Intermediate (`121-199`) |
| ---------- | ------------- | -------------------------- | ---------------------------- | ------------------------ |
| Active-low | `true` | D2 LOW | D2 HIGH | Preserve previous D2 state |
| Active-high | `false` | D2 HIGH | D2 LOW | Preserve previous D2 state |

Tests should verify both configurations with the following minimum cases:

1. Confirm the default D2 state is OFF after `setup()`.
2. Confirm an active-low relay turns on at D2 LOW and off at D2 HIGH.
3. Confirm an active-high relay turns on at D2 HIGH and off at D2 LOW.
4. Confirm readings from 121 through 199 do not change the previous D2 state.
5. Confirm the LDR threshold behavior remains at 120 and 200 for both relay modes.

Before building tests or firmware, confirm the relay mode in `src/main.cpp` matches the hardware. An incorrect polarity configuration can leave the relay energized or cause the light to operate in reverse.

More information about PlatformIO Unit Testing:
- https://docs.platformio.org/en/latest/advanced/unit-testing/index.html
