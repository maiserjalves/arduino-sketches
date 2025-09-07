#include <SdFat.h>
#include <Arduino.h> // Date and time functions using just software, based on millis() & timer
#include <Wire.h>   // this #include still required because the RTClib depends on it
#include "RTClib.h"
#include <DHT.h>
#include <DHT_U.h>

#if defined(ARDUINO_ARCH_SAMD)
// for Zero, output on USB Serial console, remove line below if using programming port to program the Zero!
   #define Serial SerialUSB
#endif

#define DHTTYPE DHT22   // Sensor DHT 22  (AM2302)
#define DHTPIN 2 // Pino conectado ao pino de dados do sensor

// Definicoes do sensor : pino, tipo
DHT dht(DHTPIN, DHTTYPE);
//RTC_Millis rtc;
RTC_DS1307 rtc;

SdFat sdCard;
SdFile meuArquivo;
 
// Pino ligado ao CS do modulo (Pino do SDCARD adafruit)
const int chipSelect = 10;
char nome_arquivo[30] = "log_temperatua_umidade.csv";

void setup () {
    Serial.begin(9600);
    
    if (! rtc.begin()) {
      Serial.println("Couldn't find RTC");
      while (1);
    }

    if (! rtc.isrunning()) {
      Serial.println("RTC is NOT running! Setando data e hora como dia da compilação");
      // following line sets the RTC to the date & time this sketch was compiled
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      // This line sets the RTC with an explicit date & time, for example to set
      // January 21, 2014 at 3am you would call:
      // rtc.adjust(DateTime(2014, 1, 21, 3, 0, 0));
    }else{
      Serial.println("Data e hora já foram setadas!");
    }
    
    // This line sets the RTC with an explicit date & time, for example to set
    // January 21, 2014 at 3am you would call:
    // rtc.adjust(DateTime(2014, 1, 21, 3, 0, 0));
 
    // Inicializa o modulo SD
    if(!sdCard.begin(chipSelect,SPI_HALF_SPEED))sdCard.initErrorHalt();
    // Abre o arquivo 
    /*
    if (!meuArquivo.open(nome_arquivo, O_RDWR | O_CREAT | O_AT_END))
    {
      sdCard.errorHalt("Erro na abertura do arquivo log_temperatua_umidade.csv");
    }
    */
    // Iniclaiza o sensor DHT
    dht.begin();
}


String dia = "dd";
String mes = "mm";
String ano = "YYYY";
String data = "";
String hora = "hh";
String minuto = "mm";
String segundo = "ss";
String data_hora = "";
String linha_arquivo = "";
//int i = 0;

void loop()
{
    
    DateTime now = rtc.now();
    dia = now.day();
    mes = now.month();
    ano = now.year();
    hora = now.hour();
    minuto = now.minute();
    segundo = now.second();
    
    data = dia+"/"+mes+"/"+ano;
    data_hora = hora+":"+minuto+":"+segundo;
    
    Serial.print(now.year(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.day(), DEC);
    Serial.print(' ');
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.print(now.second(), DEC);
    Serial.println();

    float h = dht.readHumidity();  // Leitura da umidade
    float t = dht.readTemperature(); // Leitura da temperatura (Celsius)
  
    // Verifica se o sensor esta respondendo
    if (isnan(h) || isnan(t))
    {
      Serial.println("Falha ao ler dados do sensor DHT !!!");
      return;
    }
  
    // Mostra a temperatura no serial monitor e no display
    Serial.print("Temperatura: "); 
    Serial.print(t);
    Serial.print(" *C  ");
    
    // Mostra a umidade no serial monitor e no display
    Serial.print("Umidade : "); 
    Serial.print(h);
    Serial.println(" %");

    // Abre o arquivo 
    if (!meuArquivo.open(nome_arquivo, O_RDWR | O_CREAT | O_AT_END))
    {
      sdCard.errorHalt("Erro na abertura do arquivo log_temperatua_umidade.csv");
    }else{
      Serial.println("Arquivo aberto com sucesso!");
    }
    linha_arquivo = data+";"+data_hora+";"+t+";"+h;
    meuArquivo.println(linha_arquivo);

    // Interrompe o processo e fecha o arquivo
    Serial.println("Processo de gravacao finalizado.");
    meuArquivo.close();

    /*if(i >= 100){
      Serial.println("Retire o SD!");
      while (1) {}
    }*/
    //i++;
   
    //delay(2000);
    delay(900000);
}
