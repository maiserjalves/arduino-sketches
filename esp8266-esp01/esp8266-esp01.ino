#include <SoftwareSerial.h>

#define RX_PIN 1
#define TX_PIN 0

SoftwareSerial esp8266(RX_PIN, TX_PIN);

#define DEBUG true

void setup()
{
  Serial.begin(9600);
  esp8266.begin(115200); // baud rate padrão do ESP8266
  Serial.println("** Verificando conexão **");
  Serial.println();
  //sendData("AT+UART_DEF=9600,8,1,0,0\r\n", 2000, DEBUG);
  delay(1000);
  sendData("AT\r\n", 2000, DEBUG);
  delay(1000);
  Serial.println("** Versão de firmware **");
  Serial.println();
  delay(1000);
  sendData("AT+GMR\r\n", 2000, DEBUG); // rst
  Serial.println();
  Serial.println("** Final **");
}

void loop() {}

String sendData(String command, const int timeout, boolean debug)
{
  // Envio dos comandos AT para o modulo
  String response = "";
  esp8266.print(command);
  long int time = millis();
  while ( (time + timeout) > millis())
  {
    while (esp8266.available())
    {
      // The esp has data so display its output to the serial window
      char c = esp8266.read(); // read the next character.
      response += c;
    }
  }
  if (debug)
  {
    Serial.println(response);
  }
  return response;
}
