// Pin Tanımlamaları
const int trigPin = 9;
const int echoPin = 8;

// Motor Pinleri (L298N veya benzeri için)
// Not: PWM (hız kontrolü) için ~ işaretli pinler seçilmelidir (3, 5, 6, 9, 10, 11 gibi)
const int sagMotorIleri = 3; // PWM destekli pine çekildi
const int sagMotorGeri = 2;
const int solMotorIleri = 5; // PWM destekli pine çekildi
const int solMotorGeri = 4;

// Ayarlar
int mesafeSiniri = 30; // Durma ve dönme sınırı
int yavaslamaSiniri = 60; // Yavaşlamaya başlama sınırı

void setup() {
  // Pin modları
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pinMode(sagMotorIleri, OUTPUT);
  pinMode(sagMotorGeri, OUTPUT);
  pinMode(solMotorIleri, OUTPUT);
  pinMode(solMotorGeri, OUTPUT);

  Serial.begin(9600);
  randomSeed(analogRead(0)); // Gerçekten rastgele dönüşler için
}

void loop() {
  long sure, mesafe;
  
  // Mesafe Ölçümü
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  sure = pulseIn(echoPin, HIGH);
  mesafe = (sure / 2) / 29.1; // Cm cinsinden hesaplama

  // Karar Mekanizması
  if (mesafe > yavaslamaSiniri || mesafe == 0) {
    // Önü tamamen açık, tam gaz devam
    ileriGit(255); 
  } 
  else if (mesafe <= yavaslamaSiniri && mesafe > mesafeSiniri) {
    // Engel yaklaşıyor, hızı yarıya düşür (Yavaşlama modu)
    ileriGit(140); 
  } 
  else {
    // Engel çok yakın, çarpma riskine karşı dur ve dön!
    dur();
    delay(200);
    geriGit();
    delay(300);
    
    // Rastgele sağa veya sola dön
    if (random(0, 2) == 0) {
      sagaDon();
    } else {
      solaDon();
    }
    delay(500); // Dönüş süresi
  }
  
  delay(50); 
}

// Hareket Fonksiyonları (Hız parametresi eklendi)
void ileriGit(int hiz) {
  analogWrite(sagMotorIleri, hiz);
  digitalWrite(sagMotorGeri, LOW);
  analogWrite(solMotorIleri, hiz);
  digitalWrite(solMotorGeri, LOW);
}

void dur() {
  digitalWrite(sagMotorIleri, LOW);
  digitalWrite(sagMotorGeri, LOW);
  digitalWrite(solMotorIleri, LOW);
  digitalWrite(solMotorGeri, LOW);
}

void geriGit() {
  // Geri giderken güvenli olması için orta hızda gitmesi iyidir
  analogWrite(sagMotorIleri, LOW);
  analogWrite(sagMotorGeri, 180);
  analogWrite(solMotorIleri, LOW);
  analogWrite(solMotorGeri, 180);
}

void sagaDon() {
  analogWrite(sagMotorIleri, LOW);
  analogWrite(sagMotorGeri, 180);
  analogWrite(solMotorIleri, 180);
  analogWrite(solMotorGeri, LOW);
}

void solaDon() {
  analogWrite(sagMotorIleri, 180);
  digitalWrite(sagMotorGeri, LOW);
  digitalWrite(solMotorIleri, LOW);
  analogWrite(solMotorGeri, 180);
}
