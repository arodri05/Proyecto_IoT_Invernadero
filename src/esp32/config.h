// ==========================================
// CONFIGURACIÓN DEL SISTEMA
// ==========================================

#ifndef CONFIG_H
#define CONFIG_H

// Configuración WiFi
#define SSID "NombreWIFI"
#define PASSWORD "Contraseña"

// Configuración API
#define API_URL "http://192.168.1.100:3000/api"
#define API_KEY "tu_api_key_aqui"

// Configuración Sensor
#define DHTPIN 4
#define INTERVALO_ENVIO 30000  // 30 segundos

// Configuración Dispositivo
#define ID_SENSOR 1
#define NOMBRE_DISPOSITIVO "ESP32 - Sala Este"

#endif
