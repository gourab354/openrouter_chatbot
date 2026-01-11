#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "Your wifi name";
const char* password = "Your wifi password";

String OPENROUTER_API_KEY = "Open router api key";
String API_URL = "https://openrouter.ai/api/v1/chat/completions";

ESP8266WebServer server(80);

/* ---------------- WEB UI ---------------- */
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
</head>
<body style="background:#111;color:#0f0;font-family:Arial">
<h2> ESP8266 Chatbot</h2>
<div id="chat"></div>
<input id="msg">
<button onclick="send()">Send</button>
<script>
function send(){
 let m=msg.value;
 if(!m)return;
 chat.innerHTML+="<p><b>You:</b> "+m+"</p>";
 msg.value="";
 fetch("/chat?msg="+encodeURIComponent(m))
 .then(r=>r.text())
 .then(t=>{
  chat.innerHTML+="<p><b>Bot:</b> "+t+"</p>";
 });
}
</script>
</body>
</html>
)rawliteral";

/* ---------------- AI FUNCTION ---------------- */
String askAI(String prompt) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, API_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", "Bearer " + OPENROUTER_API_KEY);
  http.addHeader("HTTP-Referer", "http://localhost"); // REQUIRED
  http.addHeader("X-Title", "ESP8266-Chatbot");

  String body =
    "{"
    "\"model\":\"mistralai/mistral-7b-instruct\","
    "\"messages\":[{\"role\":\"user\",\"content\":\"" + prompt + "\"}]"
    "}";

  int code = http.POST(body);
  String payload = http.getString();
  http.end();

  Serial.println("\n--- OPENROUTER RAW ---");
  Serial.println(payload);

  if (code != 200) return "AI server error";

  DynamicJsonDocument doc(8192);
  DeserializationError err = deserializeJson(doc, payload);

  if (err) return "JSON error";

  return doc["choices"][0]["message"]["content"].as<String>();
}

/* ---------------- SETUP ---------------- */
void setup() {
  Serial.begin(9600);

  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", []() {
    server.send(200, "text/html", PAGE);
  });

  server.on("/chat", []() {
    String msg = server.arg("msg");
    Serial.println("\nUser: " + msg);
    String reply = askAI(msg);
    server.send(200, "text/plain", reply);
  });

  server.begin();
  Serial.println("Server started");
}

/* ---------------- LOOP ---------------- */
void loop() {
  server.handleClient();
}
