# IoT-Based Smart Irrigation System (NodeMCU ESP8266)

Automated smart irrigation controller built around a NodeMCU (ESP8266) that reads soil moisture, rain, ambient light, and temperature/humidity to drive a 5V active-LOW relay-controlled water pump in 100% ON/OFF mode.

## Features

* **Multi-sensor gating logic:** Activates the pump only when soil is dry, no rain is detected, and it is night (`soilDry && noRain && isNight`).
* **Signal conditioning:** Uses 10-sample averaging on `A0` for soil moisture, `INPUT_PULLUP` on the rain input, a 10K pull-up for bare DHT11 modules, and a 10K voltage divider to `GND` for the LDR node.
* **Open-drain relay control:** Mitigates 3.3V-to-5V active-LOW latch-up by switching the relay GPIO between `OUTPUT` + `LOW` (ON) and `INPUT`/high-impedance (OFF).
* **Serial telemetry:** Streams sensor values and pump status over UART at `115200` baud.

## Pin Mapping & Wiring

| Component | NodeMCU Pin | GPIO | Power | Notes |
| :--- | :--- | :--- | :--- | :--- |
| Relay Module (`IN`) | `D6` | `GPIO12` | `VIN` (5V) | Active-LOW; avoids `D8` (`GPIO15`) boot-pin conflicts |
| Soil Moisture Sensor | `A0` | `ADC0` | `3V3` | Analog input; smoothed over 10 samples (threshold `500`) |
| Rain Sensor (`D0`) | `D1` | `GPIO5` | `3V3` | Digital input with internal pull-up |
| DHT11 Sensor | `D4` | `GPIO2` | `3V3` | 10K pull-up to `3V3` on data line if using bare 4-pin module |
| LDR Sensor | `D5` | `GPIO14` | `3V3` | 10K resistor to `GND` forming a digital voltage divider |

Pump power is switched through the relay's `COM` and `NO` screw terminals (100% ON/OFF; mechanical relays do not support PWM speed control).

## Repository Layout

```text
.
├── firmware/
│   └── smart_irrigation/
│       └── smart_irrigation.ino
├── README.md
└── LICENSE
```

## Setup & Flashing

1. Install the **ESP8266 board package** and **DHT sensor library** in Arduino IDE.
2. Open `firmware/smart_irrigation/smart_irrigation.ino`, select your NodeMCU board and COM port, and upload.
3. Open **Serial Monitor** at `115200` baud to verify sensor readings and pump transitions.

## Troubleshooting

* **Corrupted flash / boot loops:** Perform a full chip erase (`esptool --port <PORT> erase_flash` or WebSerial ESPTool) before re-uploading.
* **Relay stays stuck ON:** Confirm `RELAY_PIN` uses the `INPUT` (high-impedance) release state rather than driving `3.3V` `HIGH`.
* **Wi-Fi station tests not associating:** Verify the SSID is on a 2.4 GHz band, check for trailing spaces or WPA3-only restrictions, and test against a 2.4 GHz hotspot.

## License

MIT License — see [LICENSE](LICENSE).
