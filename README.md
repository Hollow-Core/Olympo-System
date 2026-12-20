# Olympo System
HomeLab Development | MCP Server Integration

Descripción del proyecto:
Programación de módulos LoRa para su comunicación Half-Dúplex. Pensado para la creación de estaciones de información con gran distancia entre sí.

Tecnologías utilizadas:
Creado utilizando C++ (Arduino), con microcontroladores ESP32 que integran tecnología de conectividad LoRaWAN.

Funcionamiento:
Se asigna el ID del Nodo, se asigna su rol de comunicación (TX o RX). En caso de ser TX, el nodo enviará un string con toda la información necesaria y la lectura
del sensor que esté leyendo. En caso de ser RX, recopila el contenido utilizando Multiplexación por Código, y muestra los datos recibidos y el estado de la 
fiabilidad de la comunicación.

Requisitos:
Librerías -> SPI.h, RadioLib.h, Wire.h, Adafruit_GFX.h y Adafruit_SSD1306.h
Software -> Arduino IDE

Pruebas realizadas:
Funcionamiento ordinario y pruebas de pérdida de paquetes para su mitigación.

Fuentes de información:
Medios oficiales de Arduino y recursos consultados en GitHub y StackOverflow.