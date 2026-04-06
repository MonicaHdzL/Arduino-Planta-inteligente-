#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C
#define OLED_RESET -1 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


#define SENSOR_PIN A1
#define UMBRAL 325

 
//Inicializar pantalla 
void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    while (true); // Si no detecta pantalla, se detiene
  }

  display.clearDisplay();
  display.display();
}


void loop() {
  //Leer sensor analogico y guardar el valor en humedad
  int humedad = analogRead(SENSOR_PIN);
  Serial.println(humedad);
  display.clearDisplay();
  
  //Vamos a comparar el valor de humedad con el defino en el umbral, dependiendo del valor tendremos los ojos abiertos o cerrados
  if (humedad > UMBRAL) {
    dibujarOjosCerrados();
  } else {
    dibujarOjosAbiertos();
  }

  display.display();
  delay(100);
}


// Funcion para dibujar Ojos abiertos
void dibujarOjosAbiertos() {

  // Ojo izquierdo
  display.fillRoundRect(18, 20, 40, 25, 8, SSD1306_WHITE);
  display.fillCircle(38, 32, 8, SSD1306_BLACK);

  // Ojo derecho
  display.fillRoundRect(70, 20, 40, 25, 8, SSD1306_WHITE);
  display.fillCircle(90, 32, 8, SSD1306_BLACK);
}


// Funcion para dibujar ojos cerrados 
void dibujarOjosCerrados() {

  // Línea ojo izquierdo
  display.fillRoundRect(18, 30, 40, 5, 3, SSD1306_WHITE);

  // Línea ojo derecho
  display.fillRoundRect(70, 30, 40, 5, 3, SSD1306_WHITE);
}













