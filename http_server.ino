// ======================== HTTP HONEYPOT ========================

void setupHTTPServer() {
  // Dashboard page
  server.on("/dashboard", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = "<!DOCTYPE html><html><head>";
    html += "<title>Honeypot Dashboard</title>";
    html += "<meta charset='UTF-8'>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>";
    html += "body{font-family:Arial,sans-serif;margin:20px;background:#1a1a2e;color:#e0e0e0}";
    html += "h1{color:#e94560;border-bottom:2px solid #e94560;padding-bottom:10px}";
    html += "table{width:100%;border-collapse:collapse;margin-top:20px}";
    html += "th{background:#16213e;color:#e94560;padding:12px;text-align:left;border:1px solid #0f3460}";
    html += "td{padding:10px;border:1px solid #0f3460}";
    html += "tr:nth-child(even){background:#16213e}";
    html += "tr:hover{background:#0f3460}";
    html += ".count{font-size:18px;color:#00ff00;margin:10px 0}";
    html += ".btn{padding:10px 20px;background:#e94560;color:#fff;border:none;cursor:pointer;margin:5px}";
    html += ".btn:hover{background:#c23152}";
    html += ".nav{background:#16213e;padding:10px;margin-bottom:20px}";
    html += ".nav a{color:#e0e0e0;text-decoration:none;margin-right:20px}";
    html += ".nav a:hover{color:#e94560}";
    html += "@media(max-width:600px){td,th{padding:6px;font-size:12px}}";
    html += "</style></head><body>";
    
    html += "<div class='nav'>";
    html += "<a href='/dashboard'>Dashboard</a>";
    html += "<a href='/api/attacks'>Raw JSON</a>";
    html += "</div>";
    
    html += "<h1>ESP32 Honeypot - Attack Dashboard</h1>";
    html += "<div class='count'>Total Attacks: <span id='count'>" + String(logCount) + "</span></div>";
    html += "<button class='btn' onclick='clearLogs()'>Clear All Logs</button>";
    html += "<table><thead><tr>";
    html += "<th>Timestamp</th><th>Source IP</th><th>Port</th><th>Type</th><th>Details</th>";
    html += "</tr></thead><tbody id='logs'></tbody></table>";
    
    html += "<script>";
    html += "function fetchLogs(){";
    html += "fetch('/api/attacks').then(r=>r.json()).then(data=>{";
    html += "let tbody=document.getElementById('logs');";
    html += "tbody.innerHTML='';";
    html += "document.getElementById('count').innerText=data.length;";
    html += "data.forEach(function(attack){";
    html += "let row=tbody.insertRow();";
    html += "row.innerHTML='<td>'+attack.timestamp+'</td><td>'+attack.sourceIP+'</td><td>'+attack.sourcePort+'</td><td>'+attack.attackType+'</td><td>'+attack.details+'</td>';";
    html += "});";
    html += "});";
    html += "}";
    html += "function clearLogs(){";
    html += "fetch('/api/clear').then(()=>fetchLogs());";
    html += "}";
    html += "setInterval(fetchLogs, 5000);";
    html += "fetchLogs();";
    html += "</script></body></html>";
    
    request->send(200, "text/html", html);
    
    String clientIP = request->client()->remoteIP().toString();
    int clientPort = request->client()->remotePort();
    String details = "Headers: ";
    for (int i = 0; i < request->headers(); i++) {
      details += request->headerName(i) + "=" + request->header(i) + "; ";
    }
    addAttack(clientIP, clientPort, "HTTP", "GET", "/dashboard", details);
  });
  
  // API endpoint - get all attacks
  server.on("/api/attacks", HTTP_GET, [](AsyncWebServerRequest *request) {
    String json = attacksToJSON();
    request->send(200, "application/json", json);
  });
  
  // API endpoint - clear all attacks
  server.on("/api/clear", HTTP_GET, [](AsyncWebServerRequest *request) {
    logCount = 0;
    request->send(200, "text/plain", "Logs cleared");
  });
  
  // Fake login page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String html = "<!DOCTYPE html><html><head>";
    html += "<title>Router Admin Login</title>";
    html += "<meta charset='UTF-8'>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>";
    html += "body{font-family:Arial,sans-serif;background:linear-gradient(135deg,#667eea,#764ba2);height:100vh;margin:0;display:flex;justify-content:center;align-items:center}";
    html += ".login-box{background:#fff;padding:40px;border-radius:10px;box-shadow:0 15px 35px rgba(0,0,0,0.2);width:350px}";
    html += ".login-box h2{text-align:center;color:#333;margin-bottom:30px}";
    html += ".login-box input{width:100%;padding:12px;margin:8px 0;border:1px solid #ddd;border-radius:5px;box-sizing:border-box}";
    html += ".login-box button{width:100%;padding:12px;background:#667eea;color:#fff;border:none;border-radius:5px;cursor:pointer;font-size:16px}";
    html += ".login-box button:hover{background:#5a67d8}";
    html += ".error{color:red;text-align:center;margin-top:10px;display:none}";
    html += "</style></head><body>";
    html += "<div class='login-box'>";
    html += "<h2>Router Administration</h2>";
    html += "<form action='/login' method='POST'>";
    html += "<input type='text' name='username' placeholder='Username' required>";
    html += "<input type='password' name='password' placeholder='Password' required>";
    html += "<button type='submit'>Login</button>";
    html += "</form>";
    html += "<div class='error' id='error'>Invalid credentials. Try again.</div>";
    html += "</div></body></html>";
    
    request->send(200, "text/html", html);
    
    String clientIP = request->client()->remoteIP().toString();
    int clientPort = request->client()->remotePort();
    addAttack(clientIP, clientPort, "HTTP", "GET", "/", "Login page viewed");
  });
  
  // Login handler - capture credentials
  server.on("/login", HTTP_POST, [](AsyncWebServerRequest *request) {
    String username = "";
    String password = "";
    
    if (request->hasParam("username", true)) {
      username = request->getParam("username", true)->value();
    }
    if (request->hasParam("password", true)) {
      password = request->getParam("password", true)->value();
    }
    
    String clientIP = request->client()->remoteIP().toString();
    int clientPort = request->client()->remotePort();
    String details = "Username: " + username + " | Password: " + password;
    addAttack(clientIP, clientPort, "HTTP Login", "POST", "/login", details);
    
    Serial.println("[!] CREDENTIALS CAPTURED: " + details);
    
    String html = "<!DOCTYPE html><html><head>";
    html += "<title>Login Failed</title>";
    html += "<meta charset='UTF-8'>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>";
    html += "body{font-family:Arial,sans-serif;background:linear-gradient(135deg,#667eea,#764ba2);height:100vh;margin:0;display:flex;justify-content:center;align-items:center}";
    html += ".box{background:#fff;padding:40px;border-radius:10px;box-shadow:0 15px 35px rgba(0,0,0,0.2);width:350px;text-align:center}";
    html += ".box h2{color:#e74c3c}";
    html += ".box a{color:#667eea;text-decoration:none}";
    html += "</style></head><body>";
    html += "<div class='box'>";
    html += "<h2>Login Failed</h2>";
    html += "<p>Invalid username or password. Please try again.</p>";
    html += "<p><a href='/'>Back to Login</a></p>";
    html += "</div></body></html>";
    
    request->send(200, "text/html", html);
  });
  
  // 404 handler - log all other requests
  server.onNotFound([](AsyncWebServerRequest *request) {
    String clientIP = request->client()->remoteIP().toString();
    int clientPort = request->client()->remotePort();
    String details = "Headers: ";
    for (int i = 0; i < request->headers(); i++) {
      details += request->headerName(i) + "=" + request->header(i) + "; ";
    }
    addAttack(clientIP, clientPort, "HTTP", "GET", request->url(), details);
    request->send(404, "text/plain", "Not Found");
  });
  
  server.begin();
}
