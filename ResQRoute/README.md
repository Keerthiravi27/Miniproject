# ResQRoute – SOS Hospital Coordination (Windows + VS Code)

Physical SOS button (ESP32) → phone records voice + GPS → hospitals respond → green LED + hospital shown on the phone.

## Folder structure

```
resqroute/                      <- File > Open Folder... in VS Code
├── start.bat                   <- double-click to start the server (installs packages the first time)
├── server.js                   <- backend (+ /api/device/... routes for the button)
├── package.json
├── .env                        <- settings (port, optional translation)
├── lib/        logic.js  store.js  translate.js
├── public/     ambulance.html  index.html  hospital-matches.html  hospital-voice-inbox.html  common.js  shared.css
├── data/       hospitals.json  requests.json      (dummy database)
├── uploads/                    <- voice recordings appear here automatically
├── test/       logic.test.js
├── scripts/    open-firewall.bat  show-ip.js  test-button-press.js
├── firmware/sos_button/sos_button.ino             <- ESP32 code
└── .vscode/    tasks.json  launch.json
```

## 1. Run the website (PC) — 3 steps

1. Install **Node.js LTS** from https://nodejs.org (once).
2. In VS Code: **File → Open Folder → resqroute**. Open the terminal (**Ctrl + `**) and run:
   ```
   npm install
   npm start
   ```
   (or just double-click `start.bat`). You should see `ResQRoute running at http://localhost:5000` and a line with your PC's IP, e.g. `>> For ESP32 (SERVER_HOST) and phone: 192.168.1.50`.
3. Open in Chrome:
   - Ambulance: http://localhost:5000/ambulance.html
   - Hospital: http://localhost:5000/index.html

**Test with no hardware:** on the ambulance page allow microphone + location, then click **Simulate button press** → it starts recording → speak → click it again → SOS is sent. Accept it from the Hospital page.
VS Code shortcut: **Ctrl+Shift+B** starts the server; **Terminal → Run Task** has "Simulate button press", "Show my IP address", "Run tests".

## 2. Windows firewall (once)
Right-click `scripts\open-firewall.bat` → **Run as administrator**. (Or click **Allow** when Windows asks about Node.js.) Without this the ESP32 and the phone cannot reach the PC.

## 3. Circuit (ESP32 + breadboard)

| Part | Connect to |
|---|---|
| Push button leg 1 | **GPIO27** |
| Push button leg 2 | **GND** |
| Red LED (long leg) via 220 Ω resistor | **GPIO25** (short leg → GND) |
| Green LED (long leg) via 220 Ω resistor | **GPIO26** (short leg → GND) |

Power the ESP32 with the USB cable. Use two button legs that are diagonally opposite.

## 4. Upload the ESP32 code (Windows)

1. Install **Arduino IDE 2** (https://www.arduino.cc/en/software).
2. *File → Preferences → Additional boards manager URLs*: add
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   Then *Tools → Board → Boards Manager* → install **esp32 by Espressif Systems**.
3. Plug in the ESP32. If no COM port appears in *Tools → Port*, install the USB driver (**CP210x** or **CH340**, whichever chip is on your board) and use a **data** USB cable, not a charge-only one.
4. *Tools → Board → ESP32 Dev Module*, choose your **COM port**.
5. Open `firmware\sos_button\sos_button.ino` and edit the top:
   ```cpp
   const char* WIFI_SSID        = "YourWiFiName";
   const char* WIFI_PASS        = "YourWiFiPassword";
   const char* SERVER_HOST      = "192.168.1.50";   // the IP printed by npm start / npm run ip
   const char* AMBULANCE_NUMBER = "AMB-DEMO-01";    // same as the Ambulance field on the phone page
   ```
   The ESP32 only works on **2.4 GHz** WiFi. The PC and ESP32 must be on the same network.
6. Click **Upload**. If it shows "Connecting……", hold the **BOOT** button on the board until upload starts.
7. *Tools → Serial Monitor* at **115200**: you should see the IP address. On the ambulance page the chip changes to **SOS button: connected**.

## 5. Use it from the phone
Phone mic/GPS need a secure page. Easiest (Android Chrome, same WiFi as the PC):
1. Chrome address bar: `chrome://flags/#unsafely-treat-insecure-origin-as-secure`
2. Type `http://192.168.1.50:5000` (your PC IP) in the box, set **Enabled**, tap **Relaunch**.
3. Open `http://192.168.1.50:5000/ambulance.html`, allow microphone + location once, keep the screen on.

Then: **press the button** = start recording, **press again** = stop & send. Hospital accepts → **green LED**.

| LED | Meaning |
|---|---|
| red steady | recording |
| red slow blink | SOS sent, waiting |
| green steady | hospital accepted |
| red fast blink | all hospitals declined |
| red/green alternate | phone page not open |
| both fast blink | ESP32 can't reach the server |

## Troubleshooting
| Problem | Fix |
|---|---|
| `npm` not recognised | Install Node.js, then close and reopen VS Code |
| Both LEDs fast blink | Wrong `SERVER_HOST`, firewall (step 2), or PC and ESP32 on different WiFi |
| Chip says "SOS button: not connected" | ESP32 not powered / not on WiFi; check Serial Monitor |
| Red/green alternate | Ambulance page not open, or ambulance number differs from the firmware |
| Phone says mic blocked | Do the Chrome flag step in section 5 |
| Port 5000 already in use | Change `PORT=` in `.env` and in `SERVER_PORT` in the .ino |
| Reset all demo requests | Stop the server, put `[]` in `data\requests.json`, delete files in `uploads\` |

Limits: demo prototype on plain HTTP with dummy data; the phone page must stay open on screen; GPS without a fix is sent as a labelled simulated location. Not a certified emergency device.
