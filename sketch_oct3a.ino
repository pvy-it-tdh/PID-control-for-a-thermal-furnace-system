#include <TimerOne.h>

#define LM35_PIN A0
#define TRIAC_PIN 8
#define TRIGGER_PIN 2


#define Kp 2
#define Kd 0.001
#define Ki 0.01
float nhietdodat=60;

float nhietdo;
float t;

float E,E1,E2,alpha,gamma,beta;
float Output=0;
float LastOutput=0;
float thoigian=0;
int flag=0;
float T=1.5; //thoi gian lay mau 1.5s
float timerloop;

float tam=0;

/*HAM DOC NHIET DO*/
void Temperature()
{
  // Dùng điện áp tham chiếu mặc định (5V)

  // Tính ra điện áp LM35
  float V = ((analogRead(LM35_PIN) * 5.0/ 1023.0)/2.0);

  // LM35: 10 mV = 0.01V cho mỗi °C
  nhietdo = V * 100.0;
}


/*HAM DIEU KHIEN TRIAC*/
void TriacControl()
{
  delayMicroseconds(thoigian*1000); 
   digitalWrite(TRIAC_PIN,HIGH);
   delay(1);
   digitalWrite(TRIAC_PIN,LOW);

}

void PID()
{
  for (int i=0; i<10;i++) 
  {
    Temperature();
  tam+=nhietdo;}
  nhietdo=tam/10.0;
  tam=0;
  E=nhietdodat-nhietdo;
  alpha = 2*T*Kp + Ki*T*T + 2*Kd;
  beta = T*T*Ki - 4*Kd -2*T*Kp;
  gamma = 2*Kd;
  Output = (alpha*E + beta*E1 + gamma*E2 + 2*T*LastOutput)/(2*T);
 
  LastOutput=Output;
  E2=E1;
  E1=E;
  if (Output>9)
    Output=9;
  else if (Output<=1)
    Output=1;
  thoigian = 10-Output; /***************/
    Serial.print(Output); Serial.print("\t");
    Serial.print(thoigian); Serial.print("\t");
    Serial.println(nhietdo);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIAC_PIN,OUTPUT);
  pinMode(LM35_PIN,INPUT);
  pinMode(TRIGGER_PIN,INPUT);
  E=0;E1=0;E2=0;
  attachInterrupt(1, TriacControl,RISING);   
  Timer1.initialize(1500000); //don vi us
  Timer1.attachInterrupt(PID);
}

void loop() {
  // TriacControl();

}
