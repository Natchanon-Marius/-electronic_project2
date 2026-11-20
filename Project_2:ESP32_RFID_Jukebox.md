# Project 2: ESP32 RFID Jukebox

## 1. Project Summary & Requirements
* **Project Revision:** v1.0
* **Team Members:** 
  * Puttimeth Jaovajavanil (6809107660041)
  * Natchanon Marius Kuersteiner (6809098660101)
* **Source SoC Model:** ESP32 DevKit + Expansion Board
* **Project Summary:** An interactive RFID-controlled music player. Scanning a 13.56 MHz RFID card triggers designated audio playback via a DFPlayer Mini module and an MD8002A audio amplifier. An OLED display shows the real-time playback state, a potentiometer adjusts speaker output volume, and a stepper motor rotates a decorative disc while music is playing.
* **Accepted Requirements:** 
  * **RFID Reading:** The MFRC522 module reliably reads 13.56 MHz RFID tags/cards and maps UIDs to specific audio tracks.
  * **Volume Control:** The potentiometer and custom PCB amplifier circuit smoothly adjust speaker volume.
  * **Visual Feedback:** The OLED screen accurately displays current system states (Idle, Scanning, Playing, Track Info).
  * **System Reset:** The physical push button resets the microcontroller/system state cleanly.
  * **Mechanical Motion:** The stepper motor continuously rotates the turntable disc during audio playback and stops when paused/idle.

---

## 2. Safety & Risk Management
* **Safety Boundary:** The jukebox enclosure remains closed during normal operation. All hardware wiring, probing, and component modifications must be performed with the USB-C power cable physically disconnected.
* **Risk Assessment:** Key hazards include accidental short circuits across power rails (5V/3.3V/GND) and thermal overload of the MD8002A amplifier or ULN2003 driver IC. Mitigated via insulated connections, enclosed wiring, and current-limiting design.
* **Stop Conditions:** Immediately halt testing and unplug the USB-C cable if unstable supply voltage, unexpected current draw, unusual odors, or excessive component temperatures occur.

---

## 3. Source PSU Documentation
* **Primary Power Input:** 5V DC via USB-C port on the ESP32 Expansion Board
* **Logic Rail:** 3.3V regulated output from the ESP32 onboard AMS1117 voltage regulator (powers MFRC522 and OLED display).
* **Peripheral Power Rail:** 5V bus from the expansion board (powers DFPlayer Mini, MD8002A amplifier, and ULN2003 stepper driver).

---

## 4. Schematics & Enclosure Plan
  **Juke box Schematic:**
  ![Schematic](img/Juke_box_schemetics.jpg)
   **PCB Volume Controller Schematic:**
  ![Schematic](img/PCB_schemetics_page-0001.jpg)
  **Case Design Drawing:**
  ![Dimension Drawing](img/1_page-0001.jpg)
  ![Dimension Drawing](img/2_page-0001.jpg)
  ![Dimension Drawing](img/3_page-0001.jpg)

---

## 5. Bill of Materials (BOM)

| Identifier | Component / Description | Rating / Specification | Datasheet / Source | Qty | Cost (THB) |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **MCU** | ESP32 DevKit + Expansion Board | 3.3V Logic, 5V Input | https://documentation.espressif.com/esp32_datasheet_en.pdf | 1 | - |
| **PCB** | Custom Volume & Audio PCB | 2-Layer FR-4 | Custom Design | 1 | ฿355 |
| **U1** | DFPlayer Mini (MP3-TF-16P) | 3.2V–5V, UART Audio Decoder | https://www.electronicoscaldas.com/datasheet/DFR0299-DFPlayer-Mini-Manual.pdf | 1 | ฿26 |
| **U2** | Audio Power Amplifier (MD8002A) | 3W Mono Class-AB Amplifier | https://www.sunrom.com/download/455.pdf | 1 | ฿32 |
| **RFID** | MFRC522 RFID Reader Module | 13.56 MHz, SPI Interface, 3.3V | https://www.nxp.com/docs/en/data-sheet/MFRC522.pdf | 1 | - |
| **OLED** | OLED Display Module | 0.96" / 1.3" I2C Display | https://www.vishay.com/docs/37902/oled128o064dbpp3n00000.pdf | 1 | - |
| **M1** | Stepper Motor + ULN2003 Driver | 28BYJ-48, 5V DC, 4-Phase | https://www.allnewstep.com/product/72/5v-4-phase-stepper-motor-driver-board-uln2003 | 1 | ฿37 |
| **J1** | Speaker | 8 $\Omega$, 3 W | https://th.shp.ee/cofD9NfL | 1 | ฿41 |
| **R1–R5** | Resistors | 1kΩ, 10kΩ , 20kΩ | - | 5 | - |
| **RV1** | Potentiometer | 50kΩ | - | 1 | - |
| **C1–C4** | Decoupling / Coupling Capacitors | 100nF, 1µF | - | 4 | - |
| **SW1** | Tactile Reset Switch | Momentary SPST Push Button | https://www.microscale.net/products/tact-switch-8-8mm | 1 | - |
| **Tag** | RFID Cards / Keyfobs | 13.56 MHz ISO/IEC 14443A | https://www.nxp.com/docs/en/data-sheet/MF1S50YYX_V1.pdf | 1+ | ฿26 |

---

## 6. Engineering Calculations
* **Speaker Power & Current Draw:**
  Using the $8\ \Omega$, $3\text{ W}$ speaker driven by the MD8002A amplifier at $V_{CC} = 5\text{ V}$:
  $$I_{\text{peak}} = \sqrt{\frac{P}{R}} = \sqrt{\frac{3\text{ W}}{8\ \Omega}} \approx 0.61\text{ A}$$
* **Total System Power Budget:**
  * ESP32 + MFRC522 + OLED: $\approx 150\text{ mA}$
  * 28BYJ-48 Stepper Motor (active): $\approx 200\text{–}250\text{ mA}$
  * DFPlayer Mini + MD8002A (peak audio): $\approx 500\text{–}600\text{ mA}$
  * **Estimated Total Peak Current:** $\approx 0.9\text{–}1.0\text{ A}$ at $5\text{ V}$ ($4.5\text{–}5.0\text{ W}$), well within a standard $5\text{ V} / 2\text{ A}$ USB supply.

---

## 7. Construction Photographs
* **Internal Wiring:**
  ![Wiring](img/wiring.jpg)
* **Soldering and Assembly:**
  ![Front Assembly](img/front.jpg)
  ![Back Assembly](img/back.jpg)
  ![Natchanon Work](img/Natchanon_work.jpg)
  ![Team Assembly Work](img/Wuttiworakij_work.jpg)
* **Finished Product:**
  ![Labelling](img/labelling.jpg)
  ![Finished Product](img/finished_product.jpg)

---

## 8. Test Evidence & Measurements
* **Minimum-Load Decision:** No external minimum dummy load is required on the 5V USB rail, as the quiescent current of the ESP32, OLED, and DFPlayer Mini ($\approx 100\text{ mA}$) maintains stable voltage regulation without supply dropout.
* **Verification Test Matrix:**

| Test ID | Subsystem / Feature | Test Procedure | Pass Criteria  | Status |
| :--- | :--- | :--- | :--- | :--- |
| **T-01** | RFID Card Detection | Tap registered 13.56 MHz RFID card within 2 cm of MFRC522 antenna | Card UID read within `< 500 ms`; assigned track starts |  **PASS** |
| **T-02** | Audio & Volume Control | Rotate potentiometer from minimum to maximum during playback | Smooth gain adjustment with no clipping or distortion  | **PASS** |
| **T-03** | OLED State Display | Observe display across Boot, Idle, and Playing states | Clear, legible text with no I2C freezes or artifacts  | **PASS** |
| **T-04** | Stepper Turntable | Play audio track for 2 minutes; pause/finish track | Smooth rotation during playback; immediate stop on idle  | **PASS** |
| **T-05** | Reset Switch (`SW1`) | Press reset button mid-playback | System reboots cleanly to Idle state within 2 seconds | **PASS** |

---

## 9. Fault Log & Diagnostics

| Fault ID | Symptom / Fault | Diagnostic Evidence | Correction Applied | Retest Result |
| :--- | :--- | :--- | :--- | :--- |
| **F-01** | OLED display turned on and system powered up, but MFRC522 failed to read any RFID cards. | Pin conflict: Both the OLED display (I2C) and MFRC522 (SPI) were wired to overlapping GPIO pins on the ESP32 expansion board. | Reassigned and rewired the OLED screen (`SDA`/`SCL`) and MFRC522 (`MOSI`/`MISO`/`SCK`/`SDA`) to separate, non-conflicting GPIO pins in firmware and hardware. | Both the OLED screen and MFRC522 operate simultaneously as intended. |

---

## 10. Operating Instructions & Maintenance
* **Startup Procedure:**
  1. Ensure the enclosure is closed and all internal connections are secure.
  2. Set the volume potentiometer to a low/mid starting position.
  3. Plug the USB-C power cable into the ESP32 expansion board.
  4. Wait for the OLED screen to display the **Ready / Idle** state, then tap a registered 13.56 MHz RFID card over the reader zone.
* **Shutdown & Storage:**
  1. Wait for playback to stop or press the reset button (SW1) to halt motor and audio output.
  2. Unplug the USB-C power cable from the power source.
  3. Allow onboard decoupling capacitors (C1–C4) to discharge for at least 10 seconds before opening the case or disconnecting any external leads.

---

## 11. Individual Contributions
* **Puttimeth Jaovajavanil:** Custom PCB layout design, circuit simulations, and project presentation.
* **Natchanon Marius Kuersteiner:** Schematic design, enclosure CAD design, component soldering, hardware assembly, and technical documentation.

---

## 12. References
* TechTalkies. *ESP32 RFID Jukebox*. https://techtalkies.in/2025/04/12/esp32-rfid-jukebox/?i=2
