// SISTEMAS DE RADIOCOMUNICACIONES - PRÁCTICA 2
#include <SPI.h>                // LoRa
#include <RadioLib.h>           // LoRa
#include <Wire.h>               // SCREEN
#include <Adafruit_GFX.h>       // SCREEN
#include <Adafruit_SSD1306.h>   // SCREEN

// TEST GITHUB

// CONST BLOCK
// 1. LoRa RADIO-COM PARAMETERS
#define LORA_SCK 5
#define LORA_MISO 3
#define LORA_MOSI 6
#define LORA_CS 7
#define LORA_DIO1 33
#define LORA_RST 8
#define LORA_BUSY 34

// 2. OLED SCREEN PARAMETERS
#define SCREEN_X 128
#define SCREEN_Y 64
#define OLED_SDA 18
#define OLED_SCL 17

// VARIABLE BLOCK
SX1262 radio = new Module(LORA_CS, LORA_DIO1, LORA_RST, LORA_BUSY);     // RADIO-COM OBJ DEFINE
Adafruit_SSD1306 screen(SCREEN_X, SCREEN_Y, &Wire, -1);                 // SCREEN OBJ DEFINE
#define MAX_DATA 255    // INT VALUES [0, 255]

// PIN BLOCK
#define PIN_LDR 16
byte comState;
byte nData = 1;             // Nº DE PAQUETE ENVIADO - TX

int nDataLoop = 0;          // Nº DE VUELTAS DE nData
int nDataReceive = 0;       // Nº DE PAQUETES RECIBIDOS - RX
int nDataLost = 0;          // Nº DE PAQUETES PÉRDIDOS - RX
int nDataLost_I = 0;
int nDataLost_O = 0;

bool reboot = false;

String nodeID = "";         // NODE ID
String nodeID_Pair = "";    // NODE ID PAIR
String comMode = "";        // [ TX / RX ]
String line;                // TEXT LINE
String status;              // STATUS PHRASE SCREEN PRINTER
String cutter = ";";        // TEXT CUTTER

void setup() {

    // INIT
    Serial.begin(115200);
    SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI);
    Wire.begin(OLED_SDA, OLED_SCL);
    comState = radio.begin(868.0);  // 868.0 MHz

    // SCREEN INIT SETUP
    screen.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    screen.clearDisplay();
    screen.setTextSize(1);
    screen.setTextColor(SSD1306_WHITE);
    
    if(comState == RADIOLIB_ERR_NONE) { // WORKING

        Serial.print("NODE: ");    // NODE ID ASIGN
        status = "[ NODE ]";
        screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));
        while(nodeID.length() == 0) {
            if((Serial.available() > 0)) {

                nodeID = Serial.readStringUntil('\n');
                nodeID.trim();
                nodeID.toUpperCase();

            }
        }

        Serial.println(nodeID);
        screen.clearDisplay();

        status = "< NODE - " + nodeID + " >";
        screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 8));

        Serial.println("SELECT YOUR COM MODE: [ TX / RX ]");    // COM MODE ASIGN
        status = "[ TX / RX ]";
        screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));
        while(comMode.length() == 0) {
            if((Serial.available() > 0)) {

                comMode = Serial.readStringUntil('\n');
                comMode.trim();
                comMode.toUpperCase();

            }
        }

        screen.clearDisplay();

        if((comMode == "TX") || (comMode == "T")) { // TX MODE

            // INPUTS ASSIGN
            Serial.println("< INPUTS ASSIGN >");
            Serial.println(" - PIN LDR: " + String(PIN_LDR) + "\n");   // ANALOG

            comMode = "TX"; // CONFIRM TX MODE
            Serial.println("COM MODE - " + comMode);
            Serial.println("< " + comMode + " MODE >\n");
            status = "< " + comMode + " MODE >";
            screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 8));

        } else if((comMode == "RX") || (comMode == "R")) { // RX MODE

            Serial.print("NODE PAIR: ");    // NODE ID PAIR ASIGN
            status = "[ NODE PAIR ]";
            screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));
            while(nodeID_Pair.length() == 0) {
                if((Serial.available() > 0)) {

                    nodeID_Pair = Serial.readStringUntil('\n');
                    nodeID_Pair.trim();
                    nodeID_Pair.toUpperCase();

                }
            }

            Serial.println(nodeID_Pair);
            screen.clearDisplay();

            comMode = "RX"; // CONFIRM RX MODE
            Serial.println("COM MODE - " + comMode);
            Serial.println("< " + comMode + " MODE >\n");
            status = "< " + comMode + " MODE >";
            screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 8));  
        
        } else {

            Serial.println("- COM MODE ERROR | Ex01M  -\n");
            status = "- ERROR Ex01M -";
            screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2)); 
        
        }

    } else {    // COM STATE ERROR

        Serial.println("- COM STATE ERROR | Ex01S -\n");
        status = "- ERROR Ex01S -";
        screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));

    }

}

void loop() {

    if(comMode == "TX") {   // TX MODE - TRANSMIT

        // MESSAGE SENT
        // FORMAT: NODE-ID;DATA-TYPE;VALUE;NºDATA
        double sensorValue = analogRead(PIN_LDR);
                    
        if(nData == 0) {    // LOOP UPTADE
                
            nData = 1;      // nData = (0, 255] / n € N
            nDataLoop++;

        }

        Serial.println("SENSOR VALUE: " + String(sensorValue));
        Serial.println("LOOP: " + String(nDataLoop));
        line = "NODE" + nodeID + ";LIGHT;" + String(sensorValue) + ";" + String(nData);
        comState = radio.transmit(line);
        screenClearArea(0, (SCREEN_Y / 4));

        if(comState == RADIOLIB_ERR_NONE) { // WORKING

            Serial.println("> TRANSMIT: " + line + '\n');
            status = "> " + line;
            screenPrinter(status, 0, (SCREEN_Y / 2.5));
            nData++;

        } else {    // COM STATE ERROR

            Serial.println("- COM STATE ERROR | Ex02S -\n");
            status = "- ERROR Ex02S -";
            screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));

        }

        //delay(2000);    // DIF - TX

    } else if(comMode == "RX") {    // RX MODE - RECEIVE

        // FORMAT: NODE-ID;DATA-TYPE;VALUE;NºDATA
        comState = radio.receive(line);
        screenClearArea(0, (SCREEN_Y / 4));

        if(nodePair(nodeID_Pair) == true) {

            if(comState == RADIOLIB_ERR_NONE) { // WORKING

                if(line.indexOf(cutter) > 0) {

                    int indexValue = 0;
                    byte i = 1;
                    byte j = 0; // SPACE FORMAT PRINT

                    nDataLost_I = nDataLost_O;  // GUARDAMOS EL Nº DE PAQUETE ANTERIOR
                    Serial.println("I: " + String(nDataLost_I));

                    while(indexValue < line.length()) {

                        int index = line.indexOf(cutter, indexValue);
                        String lineRead = line.substring(indexValue, index);

                        if(i == 1) {   // NODE-ID
                            
                            Serial.println("> RECEIVE " + String(i) + " | NODE-ID: " + lineRead);
                            status = "> " + lineRead;
                            screenPrinter(status, 0, ((SCREEN_Y / 2.5) + j));

                        } else if(i == 2) {   // DATA-TYPE

                            Serial.println("> RECEIVE " + String(i) + " | DATA-TYPE: " + lineRead);
                            status = "> " + lineRead;
                            screenPrinter(status, 0, ((SCREEN_Y / 2.5) + j));

                        } else if(i == 3) {   // VALUE

                            Serial.println("> RECEIVE " + String(i) + " | VALUE: " + lineRead);
                            status = "> " + lineRead;
                            screenPrinter(status, 0, ((SCREEN_Y / 2.5) + j));

                        } else {   // NºDATA
                            
                            Serial.println("> RECEIVE " + String(i) + " | NºDATA: " + line.substring(indexValue));
                            status = "> " + line.substring(indexValue);
                            screenPrinter(status, 0, ((SCREEN_Y / 2.5) + j));                          

                            nDataLost_O = line.substring(indexValue).toInt();   // LECTURA DEL Nº PAQUETE ACTUAL
                            Serial.println("O: " + String(nDataLost_O));

                            break;

                        }

                        indexValue = index + 1;
                        i++;
                        j = j + 10;
                        
                    }

                    if(nDataReceive == 0) { // PRIMERA ITERACIÓN

                        nDataLost = 0;
                        nDataReceive++;

                    } else if(nDataLost_O > nDataLost_I) {

                        nDataLost += (nDataLost_O - nDataLost_I - 1);   // DIF ENTRE Nº DE PAQUETES - PAQUETE ACTUAL
                        nDataReceive++;
                    
                    } else {

                        if(reboot == true) {

                            nDataReceive++;
                            reboot = false;

                        } else {

                            nDataLost += (nDataLost_O - nDataLost_I - 1) + MAX_DATA;   // DIF ENTRE Nº DE PAQUETES - TIENE ENCUENTA LA VUELTA
                            nDataReceive++;

                        }

                    }

                    Serial.println("TOTAL PACKAGE RECEIVE: " + String(nDataReceive));
                    status = "| RP: " + String(nDataReceive);
                    screenPrinter(status, (SCREEN_X / 2), ((SCREEN_Y / 2.5)));

                    Serial.println("TOTAL PACKAGE LOST: " + String(nDataLost) + '\n');  
                    status = "| LP: " + String(nDataLost);                              
                    screenPrinter(status, (SCREEN_X / 2), ((SCREEN_Y / 2.5) + 10));

                } else {    // COM STATE ERROR

                    Serial.println("- COM STATE ERROR | Ex03S -\n");
                    status = "- ERROR Ex03S -";
                    screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));

                }

            } else {    // COM STATE ERROR 

                Serial.println("- COM STATE ERROR | Ex04S -\n");
                status = "- ERROR Ex04S -";
                screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));

                // DATA LOST REBOOT                
                reboot = true;

            }            

        } else {    // WRONG PAIR ERROR

            Serial.println("- WRONG PAIR ERROR | Ex01W -\n");
            status = "- ERROR Ex01W -";
            screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));

        }

    } else {    // COM MODE ERROR

        Serial.println("- COM MODE ERROR | Ex02M -\n");
        status = "- ERROR Ex02M -";
        screenPrinter(status, ((SCREEN_X / 2) - (status.length() * 2) - status.length()), (SCREEN_Y / 2));

    }

    delay(1000);

}

// METHODS 
void screenPrinter(String text, byte x, byte y) {

    screen.setCursor(x, y); // X = COLUMNAS, Y = FILAS
    screen.println(text);
    screen.display();

}

void screenClearArea(byte x, byte y) {

    screen.fillRect(x, y, SCREEN_X, SCREEN_Y, SSD1306_BLACK);   // X = COLUMNAS, Y = FILAS
    screen.display();

}

bool nodePair(String node) {

    // FORMAT: NODE-ID;DATA-TYPE;VALUE;NºDATA
    comState = radio.receive(line);
    if(line.substring(line.indexOf(cutter), 4).equals(nodeID_Pair)) {
        return true;

    } else {
        return false;
    }

}

/* ANEXO - ERROR CODES

    COM STATE   ->  Ex0NS 
    COM MODE    ->  Ex0NM
    WRONG PAIR  ->  Ex01W

*/