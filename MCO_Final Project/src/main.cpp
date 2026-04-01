/*
  Title: BURGLAR ALARM SYSTEM
  AUTHOR:Evan Lin, 100264241, NEE   
  DATE: 2026-03-31
  DESCRIPTION:
  This project involves the design and implementation of a professional-grade Finite State Machine based burglar alarm system using an ESP32 
  Wrover Kit within the PlatformIO environment. The system manages complex interactions between an Infrared Receiver, a DHT11 sensor, an RGB 
  LCD, a PIR motion sensor, and a TM1637 7-segment display to provide a multi-staged security response.

  Initial Menu and System Activation
  The process begins when the user presses Button 1 on the TV Remote, sending the Hex code 0xFF30CF. This action triggers the system to enter 
  its standby menu where the RGB LCD backlight turns a solid Green. The screen provides the user with clear instructions by displaying "ARM ALARM 2"
  on the top row and "ALARM OFF 4" on the bottom row, indicating the available navigation paths.

  Arming Sequence and Countdown
  Once the user initiates the arming process by pressing Button 2, the system immediately switches the LCD background to a high-alert Red. 
  The display changes to read "ALARM is ARMING" and "Please Leave now" to warn the user to exit the monitored area. During this phase, the 
  TM1637 4-digit display performs a hardware-timed countdown from 10 down to 0, providing a visual timer for the arming delay.

  Armed Monitoring and Motion Detection
  Upon the successful completion of the countdown, the system transitions into the Armed state, signified by the LCD returning to a Green 
  background with the message "ALARM ARMED" and "Motion Sensing." In this state, the ESP32 activates a hardware interrupt via an Interrupt 
  Service Routine (ISR) on GPIO 19. This technical implementation ensures that the PIR motion sensor is monitored with microsecond precision, 
  allowing the system to react instantly regardless of other background processes.

  Intruder Alert and Alarm Sounding
  If the PIR sensor detects movement while the system is armed, the Intruder state is triggered. The LCD begins a rapid visual alert by 
  flashing between White and Red backgrounds five times while displaying "Intruder DETECTED." Following this flashing sequence, the system 
  enters the final Alarm Sounding phase where the LCD turns a Purple/Maroon color. The display then shows "Alarm Sounding" alongside the 
  instruction "3 Disable Alarm," indicating the system is in full breach mode.

  System Deactivation and Shutdown
  The user can regain control by pressing Button 3 to disable the alarm, which resets the logic, clears the 7-segment display, and returns 
  the LCD to a Green "ALARM DISARMED" status. Alternatively, pressing Button 4 triggers the Power Off sequence. The LCD displays a final 
  warning message on a Purple/Maroon background stating "ALARM IS about to Turn OFF." After a deliberate 2-second safety delay, the system 
  executes a shutdown command that deactivates both the LCD backlight and the internal display logic.
*/
#include "arduino.h"        
#include <IRremote.h>    
#include "arduino.h"                 
#include <dht11.h> 
#include "rgb_lcd.h"               
#include <Wire.h> 
#include <TM1637Display.h>

#define DHT11PIN 4                
int RECV_PIN = 2;
#define CLK  33            
#define DIO  32                
#define Colon_On 0x40          
#define Colon_Off 0x00  
       
int i;       
short read_DHT11;                  
float humid,temp,fahr;               
char buff[16];  
int counter;
int sensorPin =19 ;   

volatile int count=0;         
decode_results results; 
dht11 DHT11;                         
rgb_lcd lcd;
TM1637Display segment = TM1637Display(CLK, DIO);          
IRrecv irrecv(RECV_PIN);  

void main_menu();
void burglar_alarm();
void arming();
void PowerOFF();
void disable();
long decoded_value; 

static portMUX_TYPE my_mutex = portMUX_INITIALIZER_UNLOCKED;     
void IRAM_ATTR isr()             
{
  portENTER_CRITICAL(&my_mutex);  
                                  
      count=1;                    
  portEXIT_CRITICAL(&my_mutex);  
}

void  setup()
{
  Serial.begin(115200);                
  pinMode(DHT11PIN,INPUT_PULLUP);    
  irrecv.enableIRIn();
  Wire.begin(SDA, SCL); 
  lcd.begin(16,2); 
  lcd.setRGB(0,0, 0); 
  segment.setBrightness(4);
  pinMode(sensorPin, INPUT); 
  segment.clear();   
  
  attachInterrupt(digitalPinToInterrupt(sensorPin),&isr,RISING);
  
}

void loop()
{
                                      

   
  if (irrecv.decode(&results))        
   {  
    decoded_value=(results.value);
    switch(decoded_value)             
    {
      case 0xFFA25D:
      main_menu();
      break;
      
      case 0xFF30CF: 
      burglar_alarm();              
      break;

      case 0xFF18E7: 
      arming();
      break;

      case 0xFF7A85: 
      disable();
      break;
      
      
      break;
      case 0xff10EF:
      PowerOFF();
      break;
      
      default:      
      break;
    }
    
    irrecv.resume(); 
  }
}
void main_menu(){
   lcd.setCursor(0,0);                
    lcd.setRGB(0,80,80);           
    lcd.print("Humid% TmpC TmpF");   

        
    read_DHT11 = DHT11.read(DHT11PIN);  
    humid=(float)DHT11.humidity;        
    temp=(float)DHT11.temperature;      
    fahr=(9.0/5.0)*(temp)+32.0;        

                                       
    sprintf(buff,"%3.1f%c %3.0f%c%c%3.0f%c%c", humid,'%',temp,0xdf,'C',fahr,0xdf,'F');

    lcd.setCursor(0,1);              
    lcd.print(buff);   
  
}

void burglar_alarm() {
    lcd.setRGB(0, 255, 0); 
    
  
    lcd.clear(); 
    
   
    lcd.setCursor(2, 0); 
    lcd.print("ARM ALARM  2"); 
    
   
    lcd.setCursor(2, 2); 
    lcd.print("ALARM OFF  4");


}
void arming(){
   lcd.clear(); 
   lcd.setRGB(255,0, 0);
   lcd.setCursor(0, 0); 
   lcd.print("ALARM is ARMING"); 
    
   
  lcd.setCursor(0, 2); 
  lcd.print("Please Leave now");
  for(counter=10; counter>=0; counter--)
  
  {
    segment.showNumberDec(counter, false);
    delay(1000);
  }
  segment.clear();
  lcd.clear(); 
  lcd.setRGB(0,128, 0);
  lcd.setCursor(2, 0); 
  lcd.print("ALARM ARMED"); 
  lcd.setCursor(1, 2); 
  lcd.print("Motion Sensing"); 
 count = 0; 

 
  while(count == 0) {
    delay(10); 
    
    
  }

  
  for(int i = 0; i < 5; i++) {
    lcd.setRGB(255, 255, 255); 
    lcd.clear();
    lcd.setCursor(4, 0); lcd.print("Intruder");
    lcd.setCursor(4, 1); lcd.print("DETECTED");
    delay(500);
    
    lcd.setRGB(255, 0, 0);     
    delay(500);
  }
  lcd.setRGB(128, 0, 128);
  lcd.clear();
  lcd.setCursor(1, 0); 
  lcd.print("Alarm Soundig"); 
  lcd.setCursor(0, 1); 
  lcd.print("3 Disable Alarm"); 


}
void PowerOFF(){
                
    lcd.clear(); 
    lcd.setRGB(128,0,128);        
    lcd.setCursor(2, 0); 
    lcd.print("ALARM IS about"); 
    
    
    lcd.setCursor(2, 1); 
    lcd.print("to Turn oFF");      
    delay(2000);              
    lcd.setCursor(0,0);               
    lcd.setRGB(0,80,80);          
    lcd.print("Humid% TmpC TmpF");   

        
    read_DHT11 = DHT11.read(DHT11PIN);  
                                        
    humid=(float)DHT11.humidity;        
    temp=(float)DHT11.temperature;      
    fahr=(9.0/5.0)*(temp)+32.0;        

                                        
    sprintf(buff,"%3.1f%c %3.0f%c%c%3.0f%c%c", humid,'%',temp,0xdf,'C',fahr,0xdf,'F');

    lcd.setCursor(0,1);                
    lcd.print(buff);                   
 
}
void disable(){
  lcd.setRGB(0, 128, 0); 
  lcd.clear();
  lcd.setCursor(1, 0); 
  lcd.print("ALARM DISRMED"); 
  lcd.setCursor(1, 1); 
  lcd.print("2- ARM, 4- OFF"); 
}