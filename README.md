# Dual Relay IR Control (ESP32 + IRremote)

This project controls two relay outputs on an ESP32 using an IR remote.

The sketch listens for IR codes, maps known codes to relay actions (ON, OFF, TOGGLE), and saves relay states in non-volatile storage so power cycles keep the last state.

## Features

- Controls 2 relays from IR remote buttons
- Supports per-relay actions: `TOGGLE`, `ON`, `OFF`
- Ignores repeat frames for cleaner button handling
- Prints protocol and raw code to Serial for learning new buttons
- Persists relay state using `Preferences` (`r1`, `r2` keys)

## Hardware

- ESP32
- IR receiver module (connected to GPIO 15 in current code)
- 2-channel relay module (or 2 single relays)
- 5V supply and proper isolation for relay load side

## Pin Mapping

- IR receiver input: `GPIO15`
- Relay 1 control: `GPIO4`
- Relay 2 control: `GPIO2`

Update these in the sketch if your wiring is different:

```cpp
const int IR_PIN = 15;
const int RELAY1_PIN = 4;
const int RELAY2_PIN = 2;
```

## IR Code Mapping

Current mapping from the sketch:

- Relay 1 Toggle: `0xFF000F7`
- Relay 1 ON: `0x2FD00F7`
- Relay 1 OFF: `0xEF100F7`
- Relay 2 Toggle: `0x9F600F7`
- Relay 2 ON: `0x00000000` (not set yet)
- Relay 2 OFF: `0x00000000` (not set yet)

Replace the placeholder Relay 2 ON/OFF values after capturing your remote button codes.

## Libraries

- `IRremote` (header used: `IRremote.hpp`)
- ESP32 `Preferences` (part of ESP32 core)

Install `IRremote` from Arduino Library Manager.

## How It Works

1. Boot:

- Opens serial at `115200`
- Loads saved relay states from `Preferences` namespace `relay-state`
- Applies state to relay pins
- Starts IR receiver with LED feedback

2. Runtime:

- Decodes incoming IR frame
- Prints protocol and raw code in hex
- If frame is not a repeat, calls `handleIR(code)`
- Matches code to relay action and updates outputs
- Saves new states immediately to flash

## Capturing Missing IR Codes

Use Serial Monitor at `115200` baud.

1. Upload sketch.
2. Press the button you want to assign.
3. Read the printed line:

- `Protocol: ... | Code: 0x...`

4. Copy the hex code and place it in:

```cpp
const uint32_t RELAY2_ON  = 0xYOUR_CODE;
const uint32_t RELAY2_OFF = 0xYOUR_CODE;
```

5. Re-upload and test.

## Behavior Notes

- Unknown buttons print `Unknown button` and do nothing.
- Repeat frames are ignored by this check:

```cpp
if (IrReceiver.decodedIRData.flags != IRDATA_FLAGS_IS_REPEAT) {
	handleIR(code);
}
```

- Relay logic is currently active-high (`HIGH` = ON). If your relay board is active-low, invert writes in `updateRelays()` and initial setup writes.

## File

- `ir-remote.ino`: main sketch

## Future Improvements

- Add debouncing or minimum interval between accepted commands
- Add long-press handling
- Add "learning mode" to save IR codes dynamically in `Preferences`
