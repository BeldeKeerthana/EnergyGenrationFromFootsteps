#ifdef ESP32
  #include <WiFi.h>
#else
  #include <ESP8266WiFi.h>
#endif

#include "ThingSpeak.h"
unsigned long ch_no = 3233149;//Replace with ThingSpeak Channel number
const char * write_api = "SYJIVFZKT7KANJCJ";//Replace with ThingSpeak write API
char ssid[] = "project01";   //wifi name
char pass[] = "project01";   //wifi password

WiFiClient  client;

#include<LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

#define sw 33
int sense;

#define buzzer 18

#define led 19

#define ANALOG_IN_PIN 34
float adc_voltage = 0.0;
float in_voltage = 0.0;
float R1 = 30000.0;
float R2 = 7500.0; 
float ref_voltage = 3.3;
int adc_value = 0;
 
void setup()
{
  Serial.begin(9600);
  pinMode(ANALOG_IN_PIN,INPUT);

  pinMode(sw,INPUT);

  pinMode(buzzer,OUTPUT);
  pinMode(led,OUTPUT);
  digitalWrite(buzzer,LOW);
  digitalWrite(led,LOW);

  pinMode(2,OUTPUT);
  digitalWrite(2,LOW);
  
  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.print("   ** READY **  ");
  delay(1500);

  lcd.clear();
  lcd.print("CONNECTING TO...");
  lcd.setCursor(0,1);
  lcd.print(ssid);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  
  while(WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print(" WIFI CONNECTED ");
  lcd.setCursor(0,1);
  lcd.print(WiFi.localIP());
  delay(1000);

  ThingSpeak.begin(client);
}
 
void loop()
{
  sense=analogRead(sw);
  sense=map(sense,0,4096,0,100);
  Serial.print("SW : ");Serial.println(sense);

  if(sense >= 30)
  {
    digitalWrite(led,HIGH);
  }
  else
  {
    digitalWrite(led,LOW);
  }
  
  adc_value = analogRead(ANALOG_IN_PIN);
  adc_voltage  = (adc_value * ref_voltage) / 4096.0;
  in_voltage = adc_voltage*(R1+R2)/R2;
  Serial.print("Input Voltage = ");
  Serial.println(in_voltage, 2);

  if(in_voltage >= 6 || in_voltage <= 3)
  {
    digitalWrite(buzzer,HIGH);
  }
  else
  {
    digitalWrite(buzzer,LOW);
  }

  senddata();
  digitalWrite(2,HIGH);delay(100);digitalWrite(2,LOW);delay(100);
}
void senddata()
{
  ThingSpeak.setField(1,in_voltage);
  ThingSpeak.setField(2,sense);
  ThingSpeak.writeFields(ch_no, write_api);
}
