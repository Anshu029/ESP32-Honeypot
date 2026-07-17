// ======================== BANNER DETECTION (Port Scan Logging) ========================

WiFiServer bannerServers[] = {
  WiFiServer(21),   // FTP
  WiFiServer(22),   // SSH
  WiFiServer(25),   // SMTP
  WiFiServer(110),  // POP3
  WiFiServer(445),  // SMB
  WiFiServer(5900), // VNC
  WiFiServer(8080), // HTTP Alt
  WiFiServer(3389)  // RDP
};

int bannerPorts[] = {21, 22, 25, 110, 445, 5900, 8080, 3389};
int bannerCount = 8;

void setupBannerDetection() {
  for (int i = 0; i < bannerCount; i++) {
    bannerServers[i].begin();
    bannerServers[i].setNoDelay(true);
  }
}

void handleBannerConnections() {
  for (int i = 0; i < bannerCount; i++) {
    if (bannerServers[i].hasClient()) {
      WiFiClient client = bannerServers[i].accept();
      String clientIP = client.remoteIP().toString();
      int clientPort = client.remotePort();
      addAttack(clientIP, clientPort, "PortScan", "PROBE", "/" + String(bannerPorts[i]), 
                "Port " + String(bannerPorts[i]) + " probed");
      client.print("\r\n");
      client.stop();
      Serial.println("[Banner] " + clientIP + " probed port " + String(bannerPorts[i]));
    }
  }
}
