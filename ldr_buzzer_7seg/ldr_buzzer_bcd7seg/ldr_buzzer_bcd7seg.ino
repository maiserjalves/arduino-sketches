#define PinoA0 4
#define PinoA1 5
#define PinoA2 6
#define PinoA3 7
#define PinoBuzzer 9

void setup() {
  Serial.begin(9600);
  pinMode(PinoA0, OUTPUT);
  pinMode(PinoA1, OUTPUT);
  pinMode(PinoA2, OUTPUT);
  pinMode(PinoA3, OUTPUT);
  pinMode(PinoBuzzer,OUTPUT);
}
int sensorValue = 0; 
void loop() {
  // put your main code here, to run repeatedly:
  sensorValue = analogRead(A0);
  unsigned int nivelAlarme = (int)(sensorValue / 100);
  Serial.println(sensorValue);
  delay(10);
  if(nivelAlarme <= 1){
    write7seg(1);noTone(PinoBuzzer);
  }else if(nivelAlarme > 1 && nivelAlarme <= 2){
    write7seg(2);noTone(PinoBuzzer);
  }else if(nivelAlarme > 2 && nivelAlarme <= 3){
    write7seg(3);noTone(PinoBuzzer);
    //tone(PinoBuzzer,261);//dó
  }else if(nivelAlarme > 3 && nivelAlarme <= 4){
    write7seg(4);noTone(PinoBuzzer);
    //tone(PinoBuzzer,293);//Ré
  }else if(nivelAlarme > 4 && nivelAlarme <= 5){
    write7seg(5);noTone(PinoBuzzer);
    //tone(PinoBuzzer,329);//Mi
  }else if(nivelAlarme > 5 && nivelAlarme <= 6){
    write7seg(6);noTone(PinoBuzzer);
    //tone(PinoBuzzer,349);//Fá
  }else if(nivelAlarme > 6 && nivelAlarme <= 7){
    write7seg(7);noTone(PinoBuzzer);
    //tone(PinoBuzzer,392);//Sol
  }else if(nivelAlarme > 7 && nivelAlarme <= 8){
    write7seg(8);noTone(PinoBuzzer);
    //tone(PinoBuzzer,440);//Lá
  }else if(nivelAlarme > 8 && nivelAlarme <= 9){
    write7seg(9);
    tone(PinoBuzzer,880);//Lá
    delay(300);
    tone(PinoBuzzer,1320);//Lá
    delay(300);
    tone(PinoBuzzer,880);//Lá
    delay(300);
    tone(PinoBuzzer,1320);//Lá
    delay(300);
  }else{
    noTone(PinoBuzzer);
    write7seg(-1);
  }
}

void write7seg(int num){
  switch(num){
    case 9:
      digitalWrite(PinoA0, HIGH);
      digitalWrite(PinoA1, LOW);
      digitalWrite(PinoA2, LOW);
      digitalWrite(PinoA3, HIGH);
      break;
    case 8:
      Serial.println("8");
      digitalWrite(PinoA0, LOW);
      digitalWrite(PinoA1, LOW);
      digitalWrite(PinoA2, LOW);
      digitalWrite(PinoA3, HIGH);
      break;
    case 7:
      Serial.println("7");
      digitalWrite(PinoA0, HIGH);
      digitalWrite(PinoA1, HIGH);
      digitalWrite(PinoA2, HIGH);
      digitalWrite(PinoA3, LOW);
      break;
    case 6:
      Serial.println("6");
      digitalWrite(PinoA0, LOW);
      digitalWrite(PinoA1, HIGH);
      digitalWrite(PinoA2, HIGH);
      digitalWrite(PinoA3, LOW);
      break;
    case 5:
      Serial.println("5");
      digitalWrite(PinoA0, HIGH);
      digitalWrite(PinoA1, LOW);
      digitalWrite(PinoA2, HIGH);
      digitalWrite(PinoA3, LOW);
      break;
    case 4:
      Serial.println("4");
      digitalWrite(PinoA0, LOW);
      digitalWrite(PinoA1, LOW);
      digitalWrite(PinoA2, HIGH);
      digitalWrite(PinoA3, LOW);
      break;  
    case 3:
      Serial.println("3");
      digitalWrite(PinoA0, HIGH);
      digitalWrite(PinoA1, HIGH);
      digitalWrite(PinoA2, LOW);
      digitalWrite(PinoA3, LOW);
      break;  
    case 2:
      Serial.println("2");
      digitalWrite(PinoA0, LOW);
      digitalWrite(PinoA1, HIGH);
      digitalWrite(PinoA2, LOW);
      digitalWrite(PinoA3, LOW);
      break;
    case 1:
      Serial.println("1");
      digitalWrite(PinoA0, HIGH);
      digitalWrite(PinoA1, LOW);
      digitalWrite(PinoA2, LOW);
      digitalWrite(PinoA3, LOW);
      break;
    case 0:
      Serial.println("0");
      digitalWrite(PinoA0, LOW);
      digitalWrite(PinoA1, LOW);
      digitalWrite(PinoA2, LOW);
      digitalWrite(PinoA3, LOW);
      break;  
    default:
      Serial.println("Limpa o display...");
      digitalWrite(PinoA0, HIGH);
      digitalWrite(PinoA1, HIGH);
      digitalWrite(PinoA2, HIGH);
      digitalWrite(PinoA3, HIGH);
      break;
  }
}

