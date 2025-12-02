#include "DigiKeyboard.h"
#include <avr/pgmspace.h>

#ifndef KEY_KP_0
#define KEY_KP_0 0x62
#define KEY_KP_1 0x59
#define KEY_KP_2 0x5A
#define KEY_KP_3 0x5B
#define KEY_KP_4 0x5C
#define KEY_KP_5 0x5D
#define KEY_KP_6 0x5E
#define KEY_KP_7 0x5F
#define KEY_KP_8 0x60
#define KEY_KP_9 0x61
#endif

const char text[] PROGMEM = 
  "Erster Eindruck:\n"
  "\n"
  "Situation\n"
  "Starke Blutung sichtbar - nein\n"
  "MILS - nein\n"
  "AVPU (Alert, Voice, Pain, Unresponsive)- A\n"
  "\n"
  "A - Atemwege\n"
  "Mund leer - Atemwege frei - Ma\xC3\x9Fnahmen -\n"
  "\n"
  "B- Atmung\n"
  "Atmung vorhanden - Atemfrequenz normal \xE2\x80\x93 Atemtiefe normal - Brustkorbbewegung beidseitig gleich- keine Atemger\xC3\xA4usche\n"
  "Kein Einsatz der AHM \xE2\x80\x93 keine Zyanose \xE2\x80\x93 Sp02 -Ma\xC3\x9Fnahmen -\n"
  "\n"
  "C- Kreislauf\n"
  "Puls peripher tastbar - Pulsfrequenz normal und rhythmisch- Rekapzeit normal-\n"
  "Hautzustand rosig warm \xE2\x80\x93 keine Starke Blutung-\n"
  "Gro\xC3\x9Fe Blutungsr\xC3\xA4ume (Brustkorb, Bauch, Becken, Oberschenkel) -\n"
  "RR  -kein EKG \xE2\x80\x93 PP  - Ma\xC3\x9Fnahmen -\n"
  "\n"
  "D - neurologische Defizite\n"
  "ZOPS unauff\xC3\xA4llig - AVPU A \xE2\x80\x93 kein FAST  - MDS unauff\xC3\xA4llig - Pupillenkontrolle unauff\xC3\xA4llig - kein Schwindel vorhanden \xE2\x80\x93 keine \xC3\x9Cbelkeit vorhanden \xE2\x80\x93 nicht Erbrochen -\n"
  "Kein Kribbeln vorhanden \xE2\x80\x93 keine Taubheit vorhanden \xE2\x80\x93 keine Schmerzen vorhanden -  Ma\xC3\x9Fnahmen -\n"
  "\n"
  "E- Exposure\n"
  "Entkleiden - nein\n"
  "S -\n"
  "A -\n"
  "M -\n"
  "P -\n"
  "L -\n"
  "E -\n"
  "R -\n"
  "Apparative Untersuchung- siehe Messwerte\n"
  "Ganzk\xC3\xB6rperuntersuchung unauff\xC3\xA4llig\n";

void sendAltCode(const char *digits) {
  // NumLock muss aktiviert sein
  DigiKeyboard.sendKeyPress(0);
  DigiKeyboard.delay(50);
  
  DigiKeyboard.sendKeyPress(0, MOD_ALT_LEFT);
  DigiKeyboard.delay(20);
  
  for (const char *p = digits; *p; ++p) {
    uint8_t key = KEY_KP_0;
    switch (*p) {
      case '0': key = KEY_KP_0; break;
      case '1': key = KEY_KP_1; break;
      case '2': key = KEY_KP_2; break;
      case '3': key = KEY_KP_3; break;
      case '4': key = KEY_KP_4; break;
      case '5': key = KEY_KP_5; break;
      case '6': key = KEY_KP_6; break;
      case '7': key = KEY_KP_7; break;
      case '8': key = KEY_KP_8; break;
      case '9': key = KEY_KP_9; break;
    }
    DigiKeyboard.sendKeyPress(key, MOD_ALT_LEFT);
    DigiKeyboard.delay(10);
    DigiKeyboard.sendKeyPress(0, MOD_ALT_LEFT);
    DigiKeyboard.delay(10);
  }
  
  DigiKeyboard.sendKeyPress(0);
  DigiKeyboard.delay(50);
}

void sendChar(char c) {
  if (c == '\n') {
    DigiKeyboard.sendKeyStroke(KEY_ENTER);
    DigiKeyboard.delay(12);
    return;
  }
  
  // Großbuchstaben
  if (c >= 'A' && c <= 'Z') {
    uint8_t key;
    if (c == 'Y') key = KEY_Z; // Y/Z Tausch für EN->DE
    else if (c == 'Z') key = KEY_Y; // Y/Z Tausch für EN->DE
    else key = c - 'A' + KEY_A;
    DigiKeyboard.sendKeyStroke(key, MOD_SHIFT_LEFT);
    DigiKeyboard.delay(12);
    return;
  }
  
  // Kleinbuchstaben
  if (c >= 'a' && c <= 'z') {
    uint8_t key;
    if (c == 'y') key = KEY_Z; // Y/Z Tausch für EN->DE
    else if (c == 'z') key = KEY_Y; // Y/Z Tausch für EN->DE
    else key = c - 'a' + KEY_A;
    DigiKeyboard.sendKeyStroke(key);
    DigiKeyboard.delay(12);
    return;
  }
  
  // Zahlen (auf EN und DE Layout identisch)
  if (c >= '0' && c <= '9') {
    uint8_t key;
    if (c == '0') key = KEY_0;
    else key = c - '1' + KEY_1;
    DigiKeyboard.sendKeyStroke(key);
    DigiKeyboard.delay(12);
    return;
  }
  
  // Sonderzeichen - Mapping EN Tastatur -> DE Ausgabe
  switch (c) {
    case ' ':
      DigiKeyboard.sendKeyStroke(KEY_SPACE);
      DigiKeyboard.delay(12);
      break;
      
    case '-':
      // Auf EN-Tastatur: / (Taste rechts neben der 0, Scancode 0x38)
      // Ergibt auf DE-System: -
      DigiKeyboard.sendKeyStroke(0x38);
      DigiKeyboard.delay(12);
      break;
      
    case '(':
      // Auf EN-Tastatur: Shift+8
      // Ergibt auf DE-System: (
      DigiKeyboard.sendKeyStroke(KEY_8, MOD_SHIFT_LEFT);
      DigiKeyboard.delay(12);
      break;
      
    case ')':
      // Auf EN-Tastatur: Shift+9
      // Ergibt auf DE-System: )
      DigiKeyboard.sendKeyStroke(KEY_9, MOD_SHIFT_LEFT);
      DigiKeyboard.delay(12);
      break;
      
    case ',':
      // Auf EN-Tastatur: , (Komma-Taste, Scancode 0x36)
      // Ergibt auf DE-System: ,
      DigiKeyboard.sendKeyStroke(0x36);
      DigiKeyboard.delay(12);
      break;
      
    case '.':
      // Auf EN-Tastatur: . (Punkt-Taste, Scancode 0x37)
      // Ergibt auf DE-System: .
      DigiKeyboard.sendKeyStroke(0x37);
      DigiKeyboard.delay(12);
      break;
      
    case ':':
      // Auf EN-Tastatur: Shift+. (Shift+Punkt, Scancode 0x37)
      // Ergibt auf DE-System: :
      DigiKeyboard.sendKeyStroke(0x37, MOD_SHIFT_LEFT);
      DigiKeyboard.delay(12);
      break;
  }
}

void sendUtf8Char(uint8_t first, uint8_t second, uint8_t third) {
  if (first == 0xC3) {
    switch (second) {
      case 0x84: sendAltCode("0196"); return; // Ä
      case 0x96: sendAltCode("0214"); return; // Ö
      case 0x9C: sendAltCode("0220"); return; // Ü
      case 0xA4: sendAltCode("0228"); return; // ä
      case 0xB6: sendAltCode("0246"); return; // ö
      case 0xBC: sendAltCode("0252"); return; // ü
      case 0x9F: sendAltCode("0223"); return; // ß
    }
  }
  if (first == 0xE2 && second == 0x80 && third == 0x93) {
    sendAltCode("0150"); // –
    return;
  }
}

void typeText() {
  uint16_t i = 0;
  while (true) {
    uint8_t c = pgm_read_byte(&text[i++]);
    if (c == 0x00) break;

    if (c < 0x80) {
      sendChar(c);
      continue;
    }

    if ((c & 0xE0) == 0xC0) {
      uint8_t c2 = pgm_read_byte(&text[i++]);
      sendUtf8Char(c, c2, 0);
      continue;
    }

    if ((c & 0xF0) == 0xE0) {
      uint8_t c2 = pgm_read_byte(&text[i++]);
      uint8_t c3 = pgm_read_byte(&text[i++]);
      sendUtf8Char(c, c2, c3);
      continue;
    }
  }
}

void setup() {}

void loop() {
  DigiKeyboard.delay(3000);
  DigiKeyboard.sendKeyStroke(0);
  typeText();
  for (;;) {
    DigiKeyboard.delay(60000);
  }
}
