# Modbus-Temperature-Sensor-ZTS-3008-WS-N01
Here’s a detailed markdown documentation for your **Arduino Uno + MAX485 + Modbus Temperature Sensor** setup.

---

# Arduino Uno with MAX485 and Modbus Temperature Sensor Setup

This document explains how to connect an **Arduino Uno** to a **Modbus RTU temperature sensor** using the **MAX485 TTL-to-RS485 transceiver** module. It covers wiring, power connections, and communication notes.

---

## 🛠 Components Used

* **Arduino Uno** (acts as Modbus master)
* **MAX485 TTL-to-RS485 transceiver module**
* **Modbus RTU temperature sensor** (RS485 interface)
* **12V DC power supply** (for the sensor)
* **Jumper wires**

---

## ⚡ Wiring Connections

### 1. Power Connections

* **MAX485 VCC** → **5V** pin of Arduino Uno
* **MAX485 GND** → **GND** pin of Arduino Uno
* **Sensor VCC** → **+12V DC** supply
* **Sensor GND** → **GND** of 12V supply
* **Arduino GND**, **MAX485 GND**, and **Sensor GND** → **Common Ground** (all grounds must be connected)

---

### 2. UART Connections (Arduino ↔ MAX485)

* **Arduino TX (D1)** → **MAX485 TX (DI pin)**
* **Arduino RX (D0)** → **MAX485 RX (RO pin)**

⚠️ Note: You connected **TX ↔ TX** and **RX ↔ RX** which works because **DI is TX** and **RO is RX** on MAX485. Normally, we think of it as `TX → DI` and `RO → RX`.

---

### 3. RS485 Bus Connections (MAX485 ↔ Sensor)

* **MAX485 A** → **Sensor A**
* **MAX485 B** → **Sensor B**

---

### 4. MAX485 Control Pins

The MAX485 requires direction control for transmit and receive:

* **DE (Driver Enable)** and **RE̅ (Receiver Enable)** must be tied together.

* Connect both to an Arduino digital pin (e.g., **D2**) so the Arduino can switch between **transmit** and **receive** modes.

* **Transmit mode (send data):**

  * `digitalWrite(DE_RE, HIGH);`

* **Receive mode (listen for data):**

  * `digitalWrite(DE_RE, LOW);`

---

## 🖧 Communication Setup

* **Protocol:** Modbus RTU
* **Baud Rate:** (depends on sensor, e.g., 9600 or 19200 baud)
* **Data Bits:** 8
* **Parity:** (check sensor datasheet, usually **None**)
* **Stop Bits:** 1

The Arduino acts as the **Modbus master**, while the temperature sensor is the **slave device**.
The sensor’s **Modbus slave address** is required to query data.

---

## ✅ Example Modbus Wiring Diagram (Text Form)

```
        +-------------------+            +-------------------+
        |   Arduino Uno     |            |   Temp Sensor     |
        |                   |            |                   |
        |   TX (D1) --------|-- DI       |                   |
        |   RX (D0) <-------|-- RO       |                   |
        |   D2 (DE/RE ctrl) |-- DE+RE    |                   |
        |   5V -------------|-- VCC      |   VCC --- +12V    |
        |   GND ------------|-- GND      |   GND --- GND     |
        +-------------------+            +-------------------+
                      |
                      v
              +-------------------+
              |     MAX485        |
              |                   |
              |   A --------------|---- A (Sensor) 
              |   B --------------|---- B (Sensor)
              +-------------------+
```

---

## 📝 Notes

1. Ensure the **baud rate, parity, and stop bits** in the Arduino code match the sensor’s configuration.
2. Always connect **all grounds together** (Arduino, MAX485, sensor, and power supply).
3. Some sensors may require **termination resistors (120Ω)** across A and B for long cable runs.

---

