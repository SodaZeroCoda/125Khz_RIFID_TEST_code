# RFID 125 kHz test

Detta repo innehåller ett enkelt Arduino-exempel för att läsa 125 kHz RFID-taggar (t.ex. EM4100-kompatibla) med hjälp av en seriell 125 kHz-läsare och SoftwareSerial.

Filer:
- `RFID125KhzTest.ino` — Arduino-sketch som läser inkommande paket från en vanlig 125 kHz-läsare, parsar tagg-ID (ASCII-hex) och skriver ut till seriell monitor.

Krav:
- Arduino (t.ex. Uno, Nano)
- 125 kHz RFID-läsarmodul som skickar ASCII-hex via seriell (många modeller använder 9600 baud och STX/ETX-ram)
- Jumperkablar

Koppling (exempel):
- RFID TX -> Arduino pin 2 (SoftwareSerial RX)
- Arduino pin 3 (TX) behöver vanligtvis inte kopplas till läsaren
- GND -> GND
- VCC -> 5V (kontrollera din modul)

Programvara:
1. Öppna `RFID125KhzTest.ino` i Arduino IDE.
2. Välj rätt kort och port.
3. Ladda upp sketchen.
4. Öppna Serielmonitorn (Tools → Serial Monitor) med 9600 baud.
5. Håll en 125 kHz-tagg nära läsaren; taggens ID (ASCII-hex) skrivs ut.

Vad sketchen gör:
- Lyssnar på SoftwareSerial (pin 2) för starttecknet 0x02 (STX).
- Läser upp till 12 tecken som ofta består av 10 tecken tagg-ID (ASCII-hex) plus 2 tecken checksum.
- Stoppar vid 0x03 (ETX) eller timeout.
- Skriver ut det hittade tagg-ID:t och rådata till seriell.

Anteckningar och felsökning:
- Kontrollera baudrate och protokoll i din läsarmoduls datablad.
- Vissa läsare använder andra paketformat; justera timeout och längder i sketchen efter behov.
- Om du inte får data, testa att byta RX-pin eller kontrollera att jordarna är sammankopplade.

Licens:
Detta exempel släpps under MIT-licensen. Se LICENSE-filen (om tillagd) eller använd följande:

MIT License

Copyright (c) 2026 SodaZeroCoda

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

[...]full MIT text can be added here if desired...