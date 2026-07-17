# ESP32 Honeypot - Attack Analysis System

An ESP32-based honeypot designed for cybersecurity education, college mini-projects, and SOC (Security Operations Center) training. This system simulates vulnerable services to capture and analyze attacker behavior in real-time.

---

## Features

### 🔍 Attack Detection
- **Fake HTTP Login Page** — Captures credential harvesting attempts (username/password)
- **Fake Telnet Shell** — Logs every command attackers run in a simulated Linux terminal
- **Port Scan Detection** — Monitors 8 common ports (21, 22, 25, 110, 445, 5900, 8080, 3389) and logs probes
- **Real-Time Logging** — Every attack is timestamped and stored

### 📊 Dashboard
- **Live Web Dashboard** — Auto-refreshes every 5 seconds
- **Attack Table** — Shows timestamp, source IP, protocol, method, path, and details
- **Attack Statistics** — Total attack count displayed in real-time

### 🔧 Technical
- **REST API** — Access logs via `/api/attacks` (JSON format)
- **Clear Logs** — `/api/clear` endpoint to reset captured data
- **NTP Sync** — Accurate timestamps via network time protocol

---

## Attack Types Captured

| Attack Type | Method | Example |
|-------------|--------|---------|
| HTTP Credential Harvesting | POST /login | `username=admin&password=12345` |
| Telnet Connection | CONNECT | Any Telnet login attempt |
| Telnet Command | CMD | `ls`, `cat secrets.txt`, `whoami` |
| Port Scan Probe | PROBE | `nmap` scan on ports 21-3389 |
| Directory Enumeration | GET | `/admin`, `/backup`, `/wp-admin` |

---

## Hardware Required

- ESP32 Development Board (ESP32-WROOM, ESP32-DevKitC, etc.)
- USB Cable (micro-USB or USB-C depending on board)

---

## Software Setup

### 1. Install Arduino IDE
Download from [arduino.cc](https://www.arduino.cc/en/software)

### 2. Add ESP32 Board Support
- **File > Preferences**
- Additional Boards Manager URLs:- **Tools > Board > Boards Manager** → Search "ESP32" → Install

### 3. Install Required Libraries
- **ESP Async WebServer** by ESP32Async
- **AsyncTCP** by ESP32Async
- **ArduinoJson** by Benoit Blanchon

### 4. Configure WiFi
Open `ESP32_Honeypot.ino` and set:
```cpp
const char* ssid = "YourWiFiName";
const char* password = "YourWiFiPassword";
5. Upload to ESP32
Select ESP32 Dev Module from Tools > Board
Select the correct COM port
Click Upload
Usage
1. Find ESP32 IP Address
Open Serial Monitor (115200 baud) → IP address displayed on boot

2. Access the Login Page



http://192.168.1.xxx
3. View Dashboard



http://192.168.1.xxx/dashboard
4. Simulate Attacks (from Kali/Linux terminal)
bash



# HTTP credential attempts
curl -X POST http://192.168.1.xxx/login -d "username=admin&password=12345"
curl -X POST http://192.168.1.xxx/login -d "username=root&password=toor"

# Port scan simulation
nmap -p 21,22,23,25,80,110,443,445 192.168.1.xxx

# Telnet shell simulation
telnet 192.168.1.xxx

# View captured logs (JSON)
curl http://192.168.1.xxx/api/attacks
API Reference


Endpoint	Method	Description
/	GET	Fake login page
/login	POST	Credential capture form
/dashboard	GET	Attack monitoring dashboard
/api/attacks	GET	Returns JSON array of all attacks
/api/clear	GET	Clears all attack logs
Project Structure



ESP32_Honeypot/
├── ESP32_Honeypot.ino    # Main file (WiFi config, setup, loop)
├── http_server.ino       # HTTP server, login page, dashboard, API
├── telnet_server.ino     # Fake Telnet shell with Linux commands
└── banners.ino           # Port scan detection module
SOC Skills Developed


Skill	Application
Log Analysis	Reviewing attack patterns in dashboard
Threat Detection	Identifying credential harvesting & port scans
Incident Response	Understanding attacker behavior
Network Monitoring	Real-time attack data collection
Forensic Analysis	Captured commands and credentials
Report Writing	Documenting findings for stakeholders
Educational Purpose Only
This project is intended for:

College cybersecurity mini-projects
SOC training and skill development
Authorized penetration testing
Educational demonstrations
Always ensure you have explicit permission before testing on any network.

License
MIT License - Free for educational and personal use.

Author
Your Name
Cybersecurity Student / Enthusiast

GitHub Profile

Acknowledgments
Espressif for ESP32 hardware
ESP32Async for WebServer libraries
Arduino community for open-source tools




---


