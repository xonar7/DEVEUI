#include <Arduino.h>

// Variables globales para almacenar el DevEUI
uint8_t DEVEUI[8];

void setup() {
  Serial.begin(115200);
  delay(2000); // Esperar a que se abra el Serial Monitor
  
  Serial.println("\n\n=================================");
  Serial.println("   OBTENER DevEUI DEL ESP32");
  Serial.println("=================================\n");
  
  // Obtener MAC address del ESP32
  uint64_t chipid = ESP.getEfuseMac(); // MAC único del chip
  
  // Generar DevEUI desde el MAC address
  // El MAC es de 6 bytes, necesitamos 8 para DevEUI
  // Añadimos 0xFFFE en medio (estándar IEEE)
  DEVEUI[0] = (chipid >> 40) & 0xFF;
  DEVEUI[1] = (chipid >> 32) & 0xFF;
  DEVEUI[2] = (chipid >> 24) & 0xFF;
  DEVEUI[3] = 0xFF; // Byte fijo
  DEVEUI[4] = 0xFE; // Byte fijo
  DEVEUI[5] = (chipid >> 16) & 0xFF;
  DEVEUI[6] = (chipid >> 8) & 0xFF;
  DEVEUI[7] = chipid & 0xFF;
  
  // Imprimir DevEUI en formato TTN (MSB first, big-endian)
  Serial.println("DevEUI (para copiar a TTN):");
  Serial.print("  ");
  for(int i = 0; i < 8; i++) {
    if (DEVEUI[i] < 0x10) Serial.print("0");
    Serial.print(DEVEUI[i], HEX);
  }
  Serial.println();
  
  // Imprimir DevEUI en formato para código C (LSB first, little-endian)
  Serial.println("\nDevEUI para código Arduino (little-endian):");
  Serial.print("  static const u1_t PROGMEM DEVEUI[8] = { ");
  for(int i = 7; i >= 0; i--) { // Orden inverso
    Serial.print("0x");
    if (DEVEUI[i] < 0x10) Serial.print("0");
    Serial.print(DEVEUI[i], HEX);
    if (i > 0) Serial.print(", ");
  }
  Serial.println(" };");
  
  Serial.println("\n=================================");
  Serial.println("INSTRUCCIONES:");
  Serial.println("1. Copia el DevEUI de arriba");
  Serial.println("2. Pégalo en TTN al registrar");
  Serial.println("3. Usa el array para tu código");
  Serial.println("=================================\n");
}

void loop() {
  // Nada aquí, solo queríamos obtener el DevEUI
  delay(10000);
}