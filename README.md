# hwesc_decoder

Small C/C++ decoder library for Hobbywing ESC telemetry frames received over CAN.

## Project status

The telemetry protocol support in this library is based on ongoing reverse engineering and is not complete yet.

Frame meanings, scaling factors, and edge cases may still change as more samples are collected.

We are also waiting for Hobbywing official documentation of the telemetry protocol, which would allow validation and completion of this decoder.

## What this library provides

Header: include/hwesc_decoder/hwesc_decoder.h

API:
- HWESC_State_t: rolling decoded telemetry state.
- uint8_t decode_temperature(uint8_t temp_raw): converts raw ADC-like MOS temperature value to Celsius through a lookup table.
- void parse_hw_esc_can(uint32_t id, uint8_t dlc, const uint8_t *data, HWESC_State_t *esc): parses one CAN frame and updates the provided state struct.

Currently decoded message groups:
- 0x52: RPM and PWM duty.
- 0x53: MOS temperature, current, throttle input.
- 0x54: bus voltage.

I'm still unsure about this. I'll have to check. As of now the values of throttle (pwm), current, voltage and RPM seems fairly accurate. 

## How to use it

### 1) Add the library to CMake

Create a target and export its include directory:

```cmake
add_library(hwesc_decoder
	lib/hwesc_decoder/src/hwesc_decoder.cpp
)

target_include_directories(hwesc_decoder PUBLIC
	${CMAKE_CURRENT_LIST_DIR}/lib/hwesc_decoder/include
)
```

Link it to your firmware/application target:

```cmake
target_link_libraries(CANTelemetry
	pico_stdlib
	hwesc_decoder
)
```

### 2) Include the header in your application

```cpp
#include "hwesc_decoder/hwesc_decoder.h"
```

### 3) Keep a state instance

```cpp
HWESC_State_t esc_state = {0};
```

### 4) Feed each received CAN frame to the parser

```cpp
parse_hw_esc_can(frame.can_id, frame.can_dlc, frame.data, &esc_state);
```

After each call, the library updates any fields available in that specific message type, while preserving previously decoded values for fields not present in the current frame.

## Notes and limitations

- Unknown message types are ignored.
- Short/incomplete frames are ignored for safety.
- Temperature conversion uses a fixed lookup table derived from reverse engineering.
- Scaling factors are best-effort and may be adjusted after official protocol details are available.
