#include <Adafruit_GFX.h>
#include <Adafruit_SSD1331.h>

#include "EspUsbHostKeybord.h"

#include "definitions_color.h"   //Static definitions for display colors.
#include "definitions_usb_hid.h" //Static definitions for USB HID codes.

#define OLED_CS  10 // OLED SPI Chip Select
#define OLED_DC  14 // OLED Data\Command
#define OLED_RS  9 // OLED Reset

Adafruit_SSD1331 display = Adafruit_SSD1331(&SPI, OLED_CS, OLED_DC, OLED_RS);

String textbuf = "";

 
void display_defaults() {
  display.setTextSize(0);

  display.setTextColor(LED_WHITE_HIGH);

  display.setRotation(0);

  display.setCursor(0,0); 
}

void display_flush() {
  //Fill OLED to flush the buffer
   display.fillScreen(LED_BLACK);
}

char return_key;

void find_key(uint8_t key , uint8_t modesel) {
  int scanned = 0;
  return_key = ' ';
  while (scanned <= sizeof(scanlist)) {
    if (key != KEY_NONE && scanned <= sizeof(scanlist)) {
      if (key == scanlist[scanned]) {
        if (modesel == KEY_MOD_LSHIFT) {
          return_key = charlist_shift[scanned];
          break;
        } else {
          return_key = charlist[scanned];
          break;
        }
      }
    } 
    if (scanned >= sizeof(scanlist)) {
      break;
    }
    scanned += 1;
  }
}

class MyEspUsbHostKeybord : public EspUsbHostKeybord {
public:
  void onKey(usb_transfer_t *transfer) {
    uint8_t *const p = transfer->data_buffer;
    bool continue_scan = true;
    find_key(p[2],p[0]);
    Serial.print(return_key);
    if (p[2] != KEY_NONE && continue_scan) {
      if (p[2] == KEY_F1 && continue_scan) {
        display.setTextColor(LED_WHITE_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_F2 && continue_scan) {
        display.setTextColor(LED_WHITE_LOW);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_F3 && continue_scan) {
        display.setTextColor(LED_RED_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }      
      if (p[2] == KEY_F4 && continue_scan) {
        display.setTextColor(LED_GREEN_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }            
      if (p[2] == KEY_F5 && continue_scan) {
        display.setTextColor(LED_BLUE_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_F6 && continue_scan) {
        display.setTextColor(LED_ORANGE_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_F7 && continue_scan) {
        display.setTextColor(LED_PURPLE_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_F8 && continue_scan) {
        display.setTextColor(LED_CYAN_HIGH);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_ENTER && continue_scan) {
        textbuf = textbuf + "\n";
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      }
      if (p[2] == KEY_BACKSPACE && continue_scan) {
        textbuf.remove(textbuf.length() - 1);
        display.setCursor(0, 0);
        display_flush();
        display.print(textbuf);
        continue_scan = false;
      } else {
        if (continue_scan ) {
          textbuf = textbuf + return_key;
          display.setCursor(0, 0);
          display_flush();
          display.print(textbuf);
        }
      }
    }
    
  };
};

MyEspUsbHostKeybord usbHost;

void display_init() {
  //This function is to make "setup()" clean.

  //Inizilate OLED Screen.
  display.begin();

  //Fill the OLED to flush the whatever left in video memory.
  display_flush();

  //Configure the defaults.
  display_defaults();
}

void splash() {
  display.setTextColor(LED_RED_HIGH);
  display.println(" ");
  display.println("Borancomn  ");
  display.setTextColor(LED_RED_LOW);
  display.println("  Engineering");
  display.println("     Firmware");
  display_defaults(); 
}
  


void setup() {
  //Inizilate the display.
  display_init();

  usbHost.begin(); //Inizilate the USB at host mode.
  
  //Inizilate da serial.
  Serial.begin(115200);
  Serial.print("Borancomn Engineering Firmware");
  
  //Bring splashscreen up.
  splash();
  
  //To make sure splash stays for a while.
  delay(2500);

  //Remove the splash.
  display_flush();

}

void loop() {
  // put your main code here, to run repeatedly:
  usbHost.task();
}
