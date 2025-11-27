#include <LiquidCrystal_PCF8574.h>
#include <Servo.h>
#include <DHT.h>

#define DHTPIN 2     // 溫濕度感測器接入的數位引腳
#define DHTTYPE DHT11   // DHT 感測器的類型
#define motorPin 9    // 馬達連接到Arduino的引腳
#define buzzerPin 10  // 蜂鳴器連接到Arduino的引腳
#define ledPin 4

const int gasSensorPin = A0;   
const int gasThreshold = 500;

LiquidCrystal_PCF8574 lcd(0x27);  // 設定i2c位址，一般情況就是0x27和0x3F兩種
DHT dht(DHTPIN, DHTTYPE); // 創建一個 DHT 物件來與感測器溝通
Servo motor; // 創建一個 Servo 物件來控制馬達

void setup() {
  Serial.begin(9600);
  dht.begin(); // 初始化 DHT 感測器
  motor.attach(motorPin); // 將馬達連接到引腳
  pinMode(buzzerPin, OUTPUT); // 將蜂鳴器設置為輸出模式

  lcd.begin(16, 2); // 初始化LCD
  lcd.setBacklight(255);
  lcd.clear();
  lcd.setCursor(0, 0);  //設定游標位置 (字,行)
  lcd.print("*~ first line.");
  lcd.setCursor(0, 1);
  lcd.print("~* second line.");
  delay(2000);  // 顯示啟動信息2秒
  lcd.clear();
}

void loop() {
  float humidity = dht.readHumidity(); // 讀取濕度（百分比）
  float temperature = dht.readTemperature(); // 讀取溫度（攝氏度）

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" *C ");

  // 更新LCD顯示
  lcd.clear();
  lcd.setCursor(0, 0);  //設定游標位置 (字,行)
  lcd.print("RH  :");  //Relative Humidity 相對濕度簡寫
  lcd.setCursor(7, 0);  
  lcd.print(humidity);
  lcd.setCursor(14, 0);
  lcd.print("%");

  lcd.setCursor(0, 1);  //設定游標位置 (字,行)
  lcd.print("Temp:");
  lcd.setCursor(7, 1);  
  lcd.print(temperature);
  lcd.setCursor(13, 1);
  lcd.print((char)223); //用特殊字元顯示符號的"度"
  lcd.setCursor(14, 1);
  lcd.print("C");

  // 根據溫度和濕度值控制馬達轉速
  int motorSpeed = map(temperature, 0, 40, 0, 180); // 將溫度映射到馬達轉速的範圍（0-180）
  motor.write(motorSpeed);

  // 如果溫度超過 45 度，開啟蜂鳴器
  if (temperature > 45) {
    digitalWrite(buzzerPin,HIGH); // 蜂鳴器發出聲音
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(buzzerPin,LOW); // 停止蜂鳴器聲音
    digitalWrite(ledPin, LOW);
    
  }
  int gasLevel = analogRead(gasSensorPin);

  
  Serial.print("Gas Level: ");
  Serial.println(gasLevel);
  if (gasLevel > 500) {
    digitalWrite(buzzerPin,HIGH); // 停止蜂鳴器聲音
    digitalWrite(ledPin, HIGH); 
  } else {
    digitalWrite(buzzerPin,LOW); // 停止蜂鳴器聲音
    digitalWrite(ledPin, LOW); 
  }
  
 
    
  delay(2000); // 每2秒更新一次數據
}
