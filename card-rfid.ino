#include <SPI.h>
#include <MFRC522.h>

// تعريف منافذ وحدة RFID
#define SS_PIN 10        // توصيل SDA مع المنفذ D10
#define RESET_PIN 9       // توصيل RST مع المنفذ D9
MFRC522 mfrc522(SS_PIN, RESET_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();  // بدء الاتصال SPI
  mfrc522.PCD_Init(); // تهيئة وحدة RFID
  Serial.println("approximite your card"); // رسالة تُظهر في Serial Monitor عند بدء التشغيل
}

void loop() {
  // التحقق مما إذا كانت هناك بطاقة RFID جديدة موجودة
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    // إذا كانت البطاقة موجودة وقابلة للقراءة، قم بقراءة الكود الخاص بها
    
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      // طباعة الكود (UID) الموجود في البطاقة بالصيغة Hexadecimal
      Serial.print(mfrc522.uid.uidByte[i], HEX); // طباعة الرقم بالصيغة HEX
      if (i < mfrc522.uid.size - 1) {
        Serial.print(" "); // إضافة مسافة بين كل رقم
      }
    }
    Serial.println(); // الانتقال إلى السطر التالي بعد طباعة الكود بالكامل

    delay(1000); // تأخير لمدة 1 ثانية بين قراءتين لتجنب التكرار السريع
  }
}
