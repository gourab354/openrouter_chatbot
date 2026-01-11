ESP8266 OpenRouter AI Chatbot 🤖🌐

A lightweight AI-powered chatbot hosted directly on an ESP8266, using OpenRouter API to access large language models like Mistral-7B-Instruct.
The chatbot runs on a local web server and can be accessed from any device on the same Wi-Fi network using a browser.

🔥 Features

🌐 Web-based chat interface hosted on ESP8266

🤖 AI responses via OpenRouter API

⚡ Uses ESP8266WebServer (no external server needed)

🔐 Secure HTTPS requests using WiFiClientSecure

📱 Mobile & desktop friendly UI

🧠 Supports any OpenRouter-supported model

🛠 Hardware Requirements

ESP8266 board (NodeMCU / Wemos D1 Mini / ESP-12)

USB cable

Wi-Fi connection

PC with Arduino IDE

📚 Software & Libraries

Install the following in Arduino IDE:

ESP8266 Board Package

ArduinoJson (v6 recommended)

Included libraries:

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>

⚙️ How It Works (Architecture)

ESP8266 connects to Wi-Fi

Hosts a local web page (/)

User enters a message

ESP8266 sends the prompt to OpenRouter API

AI model generates a response

ESP8266 parses JSON reply

Response is displayed on the web page

Browser → ESP8266 Web Server → OpenRouter API → AI Model
          ← AI Response ← JSON Parse ←

🔑 OpenRouter API Setup

Create an account at https://openrouter.ai

Generate an API key

Paste it into the code:

String OPENROUTER_API_KEY = "sk-or-v1-xxxxxxxxxxxxxxxx";


⚠️ Do NOT expose your API key in public repositories

📡 Wi-Fi Configuration

Update your Wi-Fi credentials:

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

🚀 Upload & Run

Select correct ESP8266 board & COM port

Upload the code

Open Serial Monitor (9600 baud)

Note the IP address shown:

IP: 192.168.1.xxx


Open browser and go to:

http://192.168.1.xxx

🖥 Web Interface

Minimal dark-themed UI

Real-time chat updates

No page refresh required

Works on phone & PC

Example:

You: Hello
Bot: Hi! How can I help you today?

🧠 AI Model Used
"model": "mistralai/mistral-7b-instruct"


You can replace it with any OpenRouter-supported model:

openai/gpt-3.5-turbo

meta-llama/llama-3-8b

google/gemma-7b

⚠️ Limitations

ESP8266 has limited RAM

Large responses may fail

HTTPS handled in insecure mode (setInsecure())

Not suitable for heavy conversation history

🔮 Future Improvements

Conversation memory

OLED / LCD display integration

Voice input & output

ESP32 upgrade for better performance

API key protection

Markdown rendering

🧪 Debugging Tips

If you see AI HTTP error:

Check Wi-Fi

Verify API key

Check OpenRouter rate limits

Enable Serial logs:

Serial.println(payload);

📜 License

This project is open-source and free to use for learning, experimentation, and hackathons.

👨‍💻 Author

Gourab
Electronics & Robotics Enthusiast
ESP8266 | ESP32 | AI + Hardware Projects
