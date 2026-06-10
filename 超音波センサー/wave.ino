// C++ code
//

const int ECHO = 7;//echo用のピン設定
const int TRIG = 8;//trig用のピン設定

//pulseInの戻り値は符号なしlong型なのでlong型変数を宣言
unsigned long duration;

void setup()
{
  Serial.begin(9600);    //シリアル通信の開始
  pinMode(TRIG,OUTPUT);  //trig用のピンを出力モードに設定
  pinMode(ECHO,INPUT);   //echo用のピンを入力モードに設定
}

void loop()
{
  //trigピンをLOWに設定し超音波センサーをリセット
  digitalWrite(TRIG,LOW);
  delayMicroseconds(5);
  
  //trigピンを10マイクロ秒間HIGHに設定し、
  digitalWrite(TRIG,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG,LOW);
  
  //エコーピンがHIGHになる（超音波が送信される）まで待ち、
  //HIGHからLOWになるまでの時間を測定(us)
  duration = pulseIn(ECHO,HIGH);
  
  //持続時間(ToF)*音速343m/s(0.0343cm/μs)で往復の距離を計算し、
  //往復の時間を考慮して2で割る
  //もしくは、duration / 58;
  float distance = duration*0.0343/2;
  
  //距離をシリアルモニタに出力
  Serial.print(distance);
  Serial.println(" cm");
  
  delay(500);//5ミリ秒待つ
}