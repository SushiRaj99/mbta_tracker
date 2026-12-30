# MBTA Tracker

A live train tracker for the MBTA, displayed on WS2812B LED strips. One LED is set up per station with a configurable number of spacers between them to visualize trains moving between stations. The tracker is defaulted to use a subset of the Orange line, but it can be easily configured to use any set of the stops of the available lines.

## How it works

On startup, the board fetches route and stop data from the [MBTA V3 API](https://api-v3.mbta.com), then opens a stream to track the live status of the trains. The different components of this project are broken up into separate libraries.

### LEDDriver

LEDDriver handles the functions for controlling the LED strip. If there are multiple spacer LEDs, a gradient animation will loop while a train is in transit between stations.

### MBTAClient

The MBTAClient handles pulling data from the MBTA API and tracking the status of the trains and stops. It streams updates rather than requesting at a fixed loop. Two structs are set up to hold the data that we're interested in, `Train` (used to hold information for each individual train being tracked) and `Route` (used to hold the line and stop information).

### TrainToLED

Pretty much exactly what the name is :D. It bridges the gap between the above libraries and handles setting the appropriate LEDs to reflect the states that we get from the MBTA API.

## Setup

Copy `keys.ini.example` to `keys.ini` and fill in your credentials:

```ini
[env]
build_flags =
    -DWIFI_SSID=\"your-network\"
    -DWIFI_PASSWORD=\"your-password\"
    -DMBTA_API_KEY=\"your-api-key\"
```

Get an MBTA API key at [api-v3.mbta.com](https://api-v3.mbta.com).

Configure which lines and stop ranges to display in `src/config.h`.

## Build & flash

```bash
pio run --target upload
pio device monitor
```

## Tests

```bash
# Unit tests (no board needed)
pio test -e native

# Live integration test against the real API
MBTA_API_KEY=your-key pio test -e native -f test_mbta_api_integration
```

| Suite                         | What it covers                                                                                                                                                           |
| ----------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `test_stream_parser`        | Stream event parsing and HTTP chunked transfer decoding                                                                                                                     |
| `test_mbta_stream`          | Train streaming interface using a stub                                                                                                                                   |
| `test_train_to_led`         | LED index mapping from train positions                                                                                                                                   |
| `test_mbta_api_integration` | Full pipeline against the live MBTA API. Comes with a version of the streaming class that can be run locally. This can be used to test locally before flashing the board |
