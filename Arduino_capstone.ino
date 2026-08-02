#include <Servo.h>
#include <Keypad.h>
Servo myservo;

int Temperature = 0;
int Gasen = 0;
int pos = 0;

int ledPin = 2;                
int MotorPin = 5;

int Temppin = A1;
int Gaspin = A2;

#define Password_Length 5 // Change the value as per your password length
char Data[Password_Length];
char Master[Password_Length] = "1234";

byte data_count = 0, master_count = 0;

bool Pass_is_good;
bool door = false;
char customKey; 

//KeyPad
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {13, 12, 11, 10};
byte colPins[COLS] = {9, 8, 7, 6};

Keypad customKeypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  pinMode(ledPin, OUTPUT);    
  pinMode(Temppin, INPUT);
  pinMode(Gaspin, INPUT);
  myservo.attach(3);  // attaches the servo on pin 9 to the servo object
  Serial.begin(9600);
}

void loop() {
  //Dor();
  //Tem();
  Gas();
}


void Tem() {
  Temperature = analogRead(Temppin);
  Temperature = Temperature * 0.48828125 - 49;
  Serial.println(Temperature);
}

void Gas() {
  Gasen = analogRead(Gaspin);
  Serial.println(Gasen);
  if (Gasen > 185) { 
    digitalWrite(MotorPin, 50);               
  }
  if (Gasen < 185) { 
    digitalWrite(MotorPin, LOW);               
  }
}

void Dor() {
  if (door == true) {
    customKey = customKeypad.getKey();
    if (customKey == '#') {
      ServoClose();
      delay(3000);
      door = false;
    }
  } else {
    Open();
  }
}

void clearData() {
  while (data_count != 0) { 
    Data[data_count--] = 0;
  }
  return;
}

void ServoClose() {
  for (pos = 90; pos >= 0; pos -= 10) { 
    myservo.write(pos);
  }
}

void ServoOpen() {
  for (pos = 0; pos <= 90; pos += 10) {
    myservo.write(pos);  
  }
}

void Open() {  
  customKey = customKeypad.getKey();
  if (customKey) {
    Serial.println("Key pressed: " + String(customKey));
    Data[data_count] = customKey;
    data_count++;
  }

  if (data_count == Password_Length - 1) {
    if (!strcmp(Data, Master)) {
      ServoOpen();
      door = true;
      delay(1000);
      ServoClose();
      door = false;      
    } else {
      door = false;
    }
    delay(1000);
    clearData();
  }
}


