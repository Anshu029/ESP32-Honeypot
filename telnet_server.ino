// ======================== TELNET HONEYPOT ========================

WiFiClient telnetClients[5];  // Max 5 concurrent telnet connections

String fakeHostname = "router";
String fakeUser = "admin";
String currentDir = "/home/admin";
String fakeIP = "";

void setupTelnetServer() {
  fakeIP = WiFi.localIP().toString();
  if (fakeIP == "0.0.0.0") fakeIP = "192.168.4.1";
  telnetServer.begin();
  Serial.println("[+] Telnet honeypot on port 23");
}

String getPrompt() {
  return fakeUser + "@" + fakeHostname + ":" + currentDir + "# ";
}

void handleTelnetConnections() {
  // Check for new connections
  if (telnetServer.hasClient()) {
    for (int i = 0; i < 5; i++) {
      if (!telnetClients[i] || !telnetClients[i].connected()) {
        telnetClients[i] = telnetServer.accept();
        
        String clientIP = telnetClients[i].remoteIP().toString();
        int clientPort = telnetClients[i].remotePort();
        addAttack(clientIP, clientPort, "Telnet", "CONNECT", "/", "Telnet connection established");
        
        // Send fake banner
        telnetClients[i].print("\r\n");
        telnetClients[i].print("  ██████╗  █████╗ ██╗   ██╗████████╗███████╗██████╗ \r\n");
        telnetClients[i].print("  ██╔══██╗██╔══██╗██║   ██║╚══██╔══╝██╔════╝██╔══██╗\r\n");
        telnetClients[i].print("  ██████╔╝███████║██║   ██║   ██║   █████╗  ██████╔╝\r\n");
        telnetClients[i].print("  ██╔══
