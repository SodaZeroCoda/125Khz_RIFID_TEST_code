#include <SoftwareSerial.h>

// SoftwareSerial(RX, TX) – vi använder bara RX (från RFID-modulens TX)
SoftwareSerial rfid(2, 3);  // RX = 2, TX = 3 (TX behöver inte kopplas till något)

void setup() {
  Serial.begin(9600);
  rfid.begin(9600);  // många 125 kHz-läsare kör 9600 baud (kolla ditt datablad)

  Serial.println("RFID 125 kHz test startar...");
  Serial.println("Håll en tagg mot läsaren.");
}

void loop() {
  // Vänta på starttecken 0x02 (STX) som många 125 kHz-läsare använder
  if (rfid.available()) {
    int b = rfid.read();
    if (b == 0x02) {
      // Läs upp till 12 tecken (10 för ID + 2 för checksum i ASCII-hex)
      char data[13];  // 12 + nullterminator
      int i = 0;

      // Vänta in resten av paketet
      while (i < 12) {
        unsigned long t0 = millis();
        while (!rfid.available()) {
          if (millis() - t0 > 50) {
            // Timeout, avbryt om inget kommer
            return;
          }
        }
        char c = rfid.read();
        // Många protokoll slutar med 0x03 (ETX)
        if (c == 0x03) break;
        data[i++] = c;
      }
      data[i] = '\0';

      // För de flesta EM4100-taggar gäller:
      // första 10 tecken = tagg-ID i ASCII-hex, sista 2 = checksum
      if (i >= 10) {
        char id[11];
        memcpy(id, data, 10);
        id[10] = '\0';

        Serial.print("Tagg hittad! ID (ASCII-hex): ");
        Serial.println(id);

        // Om du vill se alla rådata:
        Serial.print("Rådata: ");
        Serial.println(data);
      } else {
        Serial.println("Ofullständigt paket mottaget.");
      }
    }
  }
}