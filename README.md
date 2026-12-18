# IoT Automatic Plant Watering System With ESP32 / NodeMCU

An Internet of Things (IoT) project built for monitoring soil moisture and automating plant watering using an **ESP32** microcontroller connected to **Blynk** (local server). Originally started as a first IoT project while studying at university, and updated with automatic/manual watering control and sensor calibration logic.

![Functional Tree Diagram](https://github.com/zolmkoz/IoT-Automatic-plant-watering-system-With-EPS32-NodeMCU/blob/main/So%20%C4%91%E1%BB%93%20c%C3%A2y%20v%E1%BA%BD%20ch%E1%BB%A9c%20n%C4%83ng.drawio.png?raw=true)

---

## ✨ Features & How It Works

### 1. Soil Moisture Sampling & Calibration (`sendSensor()`)
- Runs every **1000 ms (1 second)** via `BlynkTimer` (`timer.setInterval(1000L, sendSensor)`).
- Reads `SOIL_PIN` (**GPIO 34**, input-only ADC pin) **10 times** with a **5 ms** delay between samples (`sum += analogRead(SOIL_PIN); delay(5);`) and computes the average (`rawValue = sum / 10`).
- Maps the averaged ADC reading from `[DRY_VALUE .. WET_VALUE]` (`3500` to `1200` by default) to a **0%–100%** soil moisture percentage using `map()` and clamps out-of-range values with `constrain(percent, 0, 100)`.
- Prints `Raw` ADC values and `Soil Moisture (%)` to the Serial Monitor at **115200 baud** (`Serial.printf("Raw: %d | Soil Moisture: %d%%\n", rawValue, percent);`) and pushes the percentage to Blynk virtual pin **V0** (`Blynk.virtualWrite(V0, percent)`).

### 2. Automatic Watering with Hysteresis
- Defaults to `autoMode = true` with `dryThreshold = 30` (%).
- When `autoMode` is enabled:
  - Turns **ON** `PUMP_PIN` (**GPIO 26**, `digitalWrite(PUMP_PIN, HIGH)`) if moisture drops below `dryThreshold` (`< 30%`).
  - Turns **OFF** `PUMP_PIN` (`digitalWrite(PUMP_PIN, LOW)`) once moisture rises above `dryThreshold + 20` (`> 50%`), using a 20% hysteresis band to prevent rapid on/off relay chattering near the threshold.

### 3. Blynk Remote Control (Virtual Pins)
- Connects via Wi-Fi to a local Blynk server at `192.168.1.5` on port `8080` (`Blynk.begin(auth, ssid, password, IPAddress(192,168,1,5), 8080)`).
- **V0:** Displays calculated soil moisture percentage (`0–100%`).
- **V1:** Manual pump control button (`BLYNK_WRITE(V1)`). Sets `PUMP_PIN` to `param.asInt()` when `autoMode` is `false` (Manual mode).
- **V2:** Mode toggle (`BLYNK_WRITE(V2)`). Switches between **Auto** (`1` / `true`) and **Manual** (`0` / `false`).

---

## 🔌 Hardware & Pin Mapping

| Component | ESP32 Pin / Config | Notes |
| :--- | :--- | :--- |
| **Soil Moisture Sensor** | `GPIO 34` (`SOIL_PIN`) | ADC input-only pin; tune `DRY_VALUE` and `WET_VALUE` to your sensor |
| **Water Pump / Relay Module** | `GPIO 26` (`PUMP_PIN`) | Configured as `OUTPUT`, initialized `LOW` in `setup()` |
| **Serial Monitor** | `115200` baud | Logs raw ADC average and calculated soil moisture `%` |
| **Blynk Server** | `192.168.1.5:8080` | Local Blynk server endpoint in current sketch |

---

## ⚙️ Configuration & Calibration

Before flashing the sketch, update these constants in your code:

- **Wi-Fi & Blynk Credentials:** Replace `auth[]`, `ssid`, and `password` with your actual credentials (ideally move them into a `secrets.h` file and add `secrets.h` to `.gitignore` so secrets aren't committed to Git).
- **Sensor Calibration:** Measure raw ADC values in dry air/soil and in wet soil/water via Serial Monitor, then adjust `DRY_VALUE` (default `3500`) and `WET_VALUE` (default `1200`).
- **Watering Thresholds:** Adjust `dryThreshold` (default
