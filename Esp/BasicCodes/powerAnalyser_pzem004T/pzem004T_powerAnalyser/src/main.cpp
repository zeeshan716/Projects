// #include <Arduino.h>
// #include <PZEM004Tv30.h>

// // ----- Pin configuration -----
// // For ESP32, you can use any free pins for UART
// #define PZEM_RX 20 // Connect to PZEM TX
// #define PZEM_TX 21 // Connect to PZEM RX

// // ----- Create PZEM object -----
// // Using hardware serial port 2
// PZEM004Tv30 pzem(Serial2, PZEM_RX, PZEM_TX);

// void setup() {
//     Serial.begin(115200);
//     Serial.println("PZEM-004T-100A Test Code (ESP32)");

//     // Initialize Serial2 for PZEM communication
//     Serial2.begin(9600, SERIAL_8N1, PZEM_RX, PZEM_TX);
// }

// void loop() {
//     // Read all available parameters
//     float voltage = pzem.voltage();
//     float current = pzem.current();
//     float power   = pzem.power();
//     float energy  = pzem.energy();
//     float freq    = pzem.frequency();
//     float pf      = pzem.pf();

//     // Print readings (check for NAN in case of communication errors)
//     if (!isnan(voltage)) {
//         Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
//     } else {
//         Serial.println("Error reading voltage");
//     }

//     if (!isnan(current)) {
//         Serial.print("Current: "); Serial.print(current); Serial.println(" A");
//     } else {
//         Serial.println("Error reading current");
//     }

//     if (!isnan(power)) {
//         Serial.print("Power: "); Serial.print(power); Serial.println(" W");
//     } else {
//         Serial.println("Error reading power");
//     }

//     if (!isnan(energy)) {
//         Serial.print("Energy: "); Serial.print(energy); Serial.println(" kWh");
//     } else {
//         Serial.println("Error reading energy");
//     }

//     if (!isnan(freq)) {
//         Serial.print("Frequency: "); Serial.print(freq); Serial.println(" Hz");
//     } else {
//         Serial.println("Error reading frequency");
//     }

//     if (!isnan(pf)) {
//         Serial.print("Power Factor: "); Serial.println(pf);
//     } else {
//         Serial.println("Error reading power factor");
//     }

//     Serial.println("-------------------------------");
//     delay(2000);
// }


/////////////////////////////// code for esp32 C3 super mini with values display on serial ////////////////////////////////////////
// #include <Arduino.h>
// #include <PZEM004Tv30.h>

// // ----- Pin configuration for ESP32-C3 Super Mini -----
// #define PZEM_RX 20 // Connects to PZEM TX
// #define PZEM_TX 21 // Connects to PZEM RX

// // ----- Create PZEM object using Serial1 -----
// PZEM004Tv30 pzem(Serial1, PZEM_RX, PZEM_TX);

// void setup() {
//     // Debugging Serial Monitor
//     Serial.begin(115200);
//     Serial.println("PZEM-004T v3.0 Test Code - ESP32-C3 Super Mini");

//     // Initialize Serial1 for PZEM communication
//     Serial1.begin(9600, SERIAL_8N1, PZEM_RX, PZEM_TX);

//     delay(1000); // Small delay for stability
// }

// void loop() {
//     // Read PZEM values
//     float voltage = pzem.voltage();
//     float current = pzem.current();
//     float power   = pzem.power();
//     float energy  = pzem.energy();
//     float freq    = pzem.frequency();
//     float pf      = pzem.pf();

//     // Voltage
//     if (!isnan(voltage)) {
//         Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
//     } else {
//         Serial.println("Error reading voltage!");
//     }

//     // Current
//     if (!isnan(current)) {
//         Serial.print("Current: "); Serial.print(current); Serial.println(" A");
//     } else {
//         Serial.println("Error reading current!");
//     }

//     // Power
//     if (!isnan(power)) {
//         Serial.print("Power: "); Serial.print(power); Serial.println(" W");
//     } else {
//         Serial.println("Error reading power!");
//     }

//     // Energy
//     if (!isnan(energy)) {
//         Serial.print("Energy: "); Serial.print(energy); Serial.println(" kWh");
//     } else {
//         Serial.println("Error reading energy!");
//     }

//     // Frequency
//     if (!isnan(freq)) {
//         Serial.print("Frequency: "); Serial.print(freq); Serial.println(" Hz");
//     } else {
//         Serial.println("Error reading frequency!");
//     }

//     // Power Factor
//     if (!isnan(pf)) {
//         Serial.print("Power Factor: "); Serial.println(pf);
//     } else {
//         Serial.println("Error reading power factor!");
//     }

//     Serial.println("-------------------------------");
//     delay(2000);
// }

/////////////////////////////// code for esp32 C3 super mini with values display on webpage //////////////////////////
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <PZEM004Tv30.h>

// ---------------- Access Point Configuration ----------------
const char* ap_ssid = "ESP32C3_Hotspot";
const char* ap_password = "123458765"; // Must be 8+ chars

IPAddress apIP(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

// ---------------- PZEM Pin Configuration ----------------
// #define PZEM_RX 20   // Connect to PZEM TX
// #define PZEM_TX 21   // Connect to PZEM RX

#define PZEM_RX 4   //  RX
#define PZEM_TX 5   //  TX

// ---------------- Objects ----------------
PZEM004Tv30 pzem(Serial1, PZEM_RX, PZEM_TX);
WebServer server(80);

// ---------------- HTML Page ----------------
String htmlPage() {
    String html = R"rawliteral(
    <!DOCTYPE html>
    <html>
    <head>
        <title>PZEM-004T Monitor</title>
        <meta name="viewport" content="width=device-width, initial-scale=1.0">
        <style>
            body { font-family: Arial; text-align: center; background-color: #111; color: white; margin: 0; }
            h1 { color: #00e676; }
            .card {
                background-color: #222;
                padding: 15px;
                margin: 10px auto;
                width: 320px;
                border-radius: 10px;
                box-shadow: 0 0 10px #00e676;
            }
            .value { font-size: 24px; font-weight: bold; }
        </style>
        <script>
            async function fetchData(){
                let response = await fetch("/data");
                let data = await response.json();
                document.getElementById("voltage").innerHTML = data.voltage + " V";
                document.getElementById("current").innerHTML = data.current + " A";
                document.getElementById("power").innerHTML = data.power + " W";
                document.getElementById("energy").innerHTML = data.energy + " kWh";
                document.getElementById("freq").innerHTML = data.frequency + " Hz";
                document.getElementById("pf").innerHTML = data.pf;
            }
            setInterval(fetchData, 2000);
            window.onload = fetchData;
        </script>
    </head>
    <body>
        <h1>PZEM-004T v3.0 Dashboard</h1>
        <div class="card"><p>Voltage</p><div class="value" id="voltage">--</div></div>
        <div class="card"><p>Current</p><div class="value" id="current">--</div></div>
        <div class="card"><p>Power</p><div class="value" id="power">--</div></div>
        <div class="card"><p>Energy</p><div class="value" id="energy">--</div></div>
        <div class="card"><p>Frequency</p><div class="value" id="freq">--</div></div>
        <div class="card"><p>Power Factor</p><div class="value" id="pf">--</div></div>
    </body>
    </html>
    )rawliteral";
    return html;
}

// ---------------- Handle Root Request ----------------
void handleRoot() {
    server.send(200, "text/html", htmlPage());
}

// ---------------- Handle JSON API ----------------
void handleData() {
    float voltage = pzem.voltage();
    float current = pzem.current();
    float power   = pzem.power();
    float energy  = pzem.energy();
    float freq    = pzem.frequency();
    float pf      = pzem.pf();

    String json = "{";
    json += "\"voltage\":" + String(isnan(voltage) ? 0 : voltage) + ",";
    json += "\"current\":" + String(isnan(current) ? 0 : current) + ",";
    json += "\"power\":"   + String(isnan(power)   ? 0 : power)   + ",";
    json += "\"energy\":"  + String(isnan(energy)  ? 0 : energy)  + ",";
    json += "\"frequency\":" + String(isnan(freq) ? 0 : freq) + ",";
    json += "\"pf\":" + String(isnan(pf) ? 0 : pf);
    json += "}";
    
    server.send(200, "application/json", json);
}

void setup() {
    Serial.begin(115200);
    Serial.println ("\nStarting Esp");

    // Configure ESP32-C3 as Hotspot
    WiFi.softAPConfig(apIP, apIP, subnet);
    WiFi.softAP(ap_ssid, ap_password);

    Serial.print("Access Point Started!\nSSID: "); 
    Serial.println(ap_ssid); 
    Serial.print("Password: "); 
    Serial.println(ap_password); 
    Serial.print("Access Dashboard: http://");
    Serial.println(apIP);

    // Initialize PZEM Serial1
    Serial1.begin(9600, SERIAL_8N1, PZEM_RX, PZEM_TX);

    // Start Web Server
    server.on("/", handleRoot);
    server.on("/data", handleData);
    server.begin();
    pzem.resetEnergy();

}

void loop() {
    server.handleClient();
}
