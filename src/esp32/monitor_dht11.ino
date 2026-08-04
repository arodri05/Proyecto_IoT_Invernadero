// ==========================================
// SISTEMA IoT - MONITOR DHT11 + ESP32
// Envío de datos a API REST
// ==========================================

#include <WiFi.h>
#include <DHTesp.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ==========================================
// CONFIGURACIÓN DEL SENSOR
// ==========================================
#define DHTPIN 4
#define INTERVALO_ENVIO 30000  // 30 segundos

// ==========================================
// CONFIGURACIÓN WI-FI
// ==========================================
const char* ssid = "NombreWIFI";
const char* password = "Contraseña";

// ==========================================
// CONFIGURACIÓN API
// ==========================================
const char* api_url = "http://192.168.1.100:3000/api/lecturas";
const char* api_key = "tu_api_key_aqui";

// ==========================================
// OBJETOS GLOBALES
// ==========================================
DHTesp dht;
HTTPClient http;
WiFiClient client;
unsigned long ultimoEnvio = 0;
int id_sensor = 1;  // ID del sensor en la base de datos

// ==========================================
// SETUP
// ==========================================
void setup() {
    Serial.begin(115200);
    dht.setup(DHTPIN, DHTesp::DHT11);
    
    Serial.println("\n=== SISTEMA IoT INVERNADERO ===");
    Serial.println("Iniciando...");
    
    // Conectar WiFi
    conectarWiFi();
}

// ==========================================
// FUNCIÓN: Conectar WiFi
// ==========================================
void conectarWiFi() {
    Serial.print("Conectando a WiFi");
    WiFi.begin(ssid, password);
    
    int intentos = 0;
    while (WiFi.status() != WL_CONNECTED && intentos < 20) {
        delay(500);
        Serial.print(".");
        intentos++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✅ Conectado a WiFi");
        Serial.print("📡 IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\n❌ Error de conexión WiFi");
        Serial.println("Reintentando en 10 segundos...");
        delay(10000);
        conectarWiFi();
    }
}

// ==========================================
// FUNCIÓN: Enviar datos a la API
// ==========================================
bool enviarLectura(float temperatura, float humedad) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("❌ No hay conexión WiFi");
        return false;
    }
    
    http.begin(client, api_url);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-API-Key", api_key);
    
    // Crear JSON
    StaticJsonDocument<200> doc;
    doc["id_sensor"] = id_sensor;
    doc["temperatura"] = temperatura;
    doc["humedad"] = humedad;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    Serial.print("📤 Enviando: ");
    Serial.println(jsonString);
    
    // Enviar POST
    int httpCode = http.POST(jsonString);
    
    if (httpCode > 0) {
        if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_CREATED) {
            Serial.println("✅ Datos enviados correctamente");
            
            // Leer respuesta
            String response = http.getString();
            Serial.print("📨 Respuesta: ");
            Serial.println(response);
            
            http.end();
            return true;
        } else {
            Serial.printf("❌ Error HTTP: %d\n", httpCode);
            String response = http.getString();
            Serial.println("Respuesta: " + response);
        }
    } else {
        Serial.printf("❌ Error de conexión: %s\n", http.errorToString(httpCode).c_str());
    }
    
    http.end();
    return false;
}

// ==========================================
// FUNCIÓN: Obtener configuración de la API
// ==========================================
bool obtenerConfiguracion(int dispositivo_id) {
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }
    
    String url = "http://192.168.1.100:3000/api/configuracion/dispositivo/" + String(dispositivo_id);
    http.begin(client, url);
    http.addHeader("X-API-Key", api_key);
    
    int httpCode = http.GET();
    
    if (httpCode == HTTP_CODE_OK) {
        String response = http.getString();
        Serial.println("📋 Configuración obtenida:");
        Serial.println(response);
        http.end();
        return true;
    }
    
    http.end();
    return false;
}

// ==========================================
// LOOP PRINCIPAL
// ==========================================
void loop() {
    unsigned long ahora = millis();
    
    if (ahora - ultimoEnvio >= INTERVALO_ENVIO) {
        // Leer sensor
        float temperatura = dht.getTemperature();
        float humedad = dht.getHumidity();
        
        // Validar lecturas
        if (isnan(temperatura) || isnan(humedad)) {
            Serial.println("⚠️ Error al leer el sensor DHT11");
            ultimoEnvio = ahora;
            return;
        }
        
        Serial.printf("\n🌡️ Temperatura: %.1f°C\n", temperatura);
        Serial.printf("💧 Humedad: %.1f%%\n", humedad);
        
        // Enviar a la API
        if (enviarLectura(temperatura, humedad)) {
            ultimoEnvio = ahora;
        } else {
            Serial.println("⚠️ Reintentando en 5 segundos...");
            delay(5000);
        }
    }
    
    // Pequeña pausa
    delay(100);
}
