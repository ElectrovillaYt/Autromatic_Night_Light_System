# Automatic Night Light Operating System Using Arduino Nano

## 1. Project Overview [Click here to watch on YouTube @ElectroVilla](https://youtu.be/Xsx1dNSnjzs)

This project implements an automatic street light control system using an Arduino Nano and an LDR (Light Dependent Resistor).

The system detects surrounding light intensity and automatically switches a relay ON or OFF based on predefined light thresholds.

Two relay configurations are supported:

- **5V Relay Module:** Powered directly by the Arduino Nano. (active-low/high)
- **12V Relay Module:** Powered using a separate 12V DC power supply. (active-low/high)

## 2. Components Required

| Component                       |      Quantity |
| ------------------------------- | ------------: |
| Arduino Nano                    | 1 per circuit |
| LDR (Light Dependent Resistor)  | 1 per circuit |
| 10kΩ Resistor                   | 1 per circuit |
| 5V/12V Single-Channel Relay Module  |             1 |
| 12V DC Power Supply             |             1 |
| Connecting Wires                |   As required |

## 3. Circuit Configurations

![Circuit diagram](Circuit_diagram/image.png)

### A. 5V Relay Module Configuration

The relay module receives power directly from the Arduino Nano.

**Connections:**

| Arduino Nano | Relay / Component              |
| ------------ | ------------------------------ |
| 5V           | Relay VCC                      |
| D2           | Relay IN                       |
| GND          | Relay GND                      |
| A1           | LDR and 10kΩ resistor junction |
| 5V           | LDR other terminal             |
| GND          | 10kΩ resistor other terminal   |

The LDR and 10kΩ resistor form a voltage divider, with their junction connected to analog pin A1.

### B. 12V Relay Module Configuration

The relay module receives power from a separate 12V DC supply, while the Arduino Nano handles light sensing and relay control.

**Connections:**

| Arduino Nano / Supply | Relay / Component              |
| --------------------- | ------------------------------ |
| D2                    | Relay IN                       |
| Arduino GND           | Relay GND                      |
| External 12V (+)      | Relay VCC                      |
| External 12V (−)      | Arduino GND                    |
| A1                    | LDR and 10kΩ resistor junction |
| 5V                    | LDR other terminal             |
| GND                   | 10kΩ resistor other terminal   |

The external 12V supply negative terminal and Arduino GND must be connected to establish a common ground.

**Note:** Both circuit configurations must remain electrically independent. Do not connect the two Arduino Nano boards or their power supplies together.

## 4. Arduino Pin Configuration

| Arduino Pin | Function                   |
| ----------- | -------------------------- |
| A1          | LDR analog input           |
| D2          | Relay control output       |
| 5V          | Sensor and 5V relay supply |
| GND         | Ground connection          |

## 5. Working Principle

The LDR detects ambient light intensity and changes its resistance according to surrounding illumination.

The Arduino Nano reads the analog voltage through pin A1 and converts it into a digital value ranging from 0 to 1023.

### Relay Trigger Configuration

Relay modules do not all use the same trigger polarity. The trigger mode is configured in `src/main.cpp` by the `isActiveLow` setting:

```cpp
#define isActiveLow true
```

Set `isActiveLow` according to the relay module being used:

| Relay type | `isActiveLow` value | Dark / light ON D2 state | Bright / light OFF D2 state |
| ---------- | ------------------- | ------------------------ | -------------------------- |
| Active-low relay | `true` | LOW | HIGH |
| Active-high relay | `false` | HIGH | LOW |

- **Active-low relay:** The relay energizes or activates when D2 is LOW. Keep `isActiveLow true` for modules where the IN pin activates the relay at 0 V or GND.
- **Active-high relay:** The relay energizes or activates when D2 is HIGH. Change the value to `false` for modules where the IN pin activates the relay at 5 V.

This setting only changes the Arduino D2 output polarity. The LDR threshold values and hysteresis remain unchanged. The default state is always OFF until the relay mode is properly configured.

The system operates using two threshold values:

| LDR Reading | Condition          | Relay Output              |
| ----------- | ------------------ | ------------------------- |
| 0–120       | Darkness           | ON polarity for relay type |
| 121–199     | Intermediate light | Previous state maintained |
| 200–1023    | Brightness         | OFF polarity for relay type |

### Automatic Switching Logic

1. When the surrounding environment becomes dark, the analog reading decreases to 120 or below:
   - Active-low relay (`isActiveLow true`): Arduino sets D2 LOW.
   - Active-high relay (`isActiveLow false`): Arduino sets D2 HIGH.
2. When sufficient light is detected, the reading increases to 200 or above:
   - Active-low relay (`isActiveLow true`): Arduino sets D2 HIGH.
   - Active-high relay (`isActiveLow false`): Arduino sets D2 LOW.
3. Between 121 and 199, the relay retains its previous state.

This dual-threshold mechanism provides hysteresis, reducing unnecessary switching when light intensity fluctuates around the threshold.

Before building and uploading the firmware, open `src/main.cpp` and configure `isActiveLow` for the relay module:

- Use `#define isActiveLow true` for an active-low relay.
- Use `#define isActiveLow false` for an active-high relay.

## 6. Threshold Configuration

| Parameter                      |  Value |
| ------------------------------ | -----: |
| Darkness detection threshold   |    120 |
| Brightness detection threshold |    200 |
| Reading interval               |  50 ms |
| Serial communication baud rate |   9600 |
| Analog input range             | 0–1023 |

Threshold values can be adjusted according to the surrounding environment using readings observed through the Arduino Serial Monitor.

## 7. Important Precautions

- Ensure the relay module operates at its specified supply voltage.
- Verify that the 12V relay module accepts a 5V logic signal at its IN pin.
- Never connect 12V directly to the Arduino Nano 5V pin.
- Maintain a common GND between the Arduino and external 12V supply in the 12V configuration.
- Keep both circuit configurations electrically independent.
- Verify relay trigger polarity. Some relay modules are active-LOW and may require inverted control logic.
- Use relay contacts rated for the connected lighting load.
- Take appropriate precautions when working with AC mains voltage.

## 8. Expected Output

The system automatically controls the connected lighting load according to ambient light conditions:

- **Dark environment:** Light switches ON.
- **Bright environment:** Light switches OFF.
- **Intermediate environment:** Previous relay state is maintained.

---

**Project:** Automatic Night Light System Using Arduino

Making and Demo Video: [Click here to watch on YouTube @ElectroVilla](https://youtu.be/Xsx1dNSnjzs)

Controlle&#x72;**:** Arduino Nano

**Sensor:** LDR with 10kΩ voltage divider

**Output:** 5V or 12V Single-Channel Relay Module
