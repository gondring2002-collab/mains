
#include <Wire.h>
#include "SparkFun_VL53L1X.h"

SFEVL53L1X distanceSensor;

int roiSize = 2;
const int roiMax = 16;

float jarakNominal = 0;

unsigned long waktuROI = 0;

bool pengukuranAktif = false;
bool menungguInput = true;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Serial.println("=== VL53L1X AUTO ROI TEST ===");

  if (distanceSensor.begin() != 0) {
    Serial.println("Sensor gagal inisialisasi!");
    while (1);
  }

  distanceSensor.setDistanceModeLong();
  distanceSensor.setTimingBudgetInMs(50);
  distanceSensor.setIntermeasurementPeriod(105);

  Serial.println("Sensor siap.");
  Serial.println("Masukkan jarak nominal (cm):");
}

void loop() {

  // ==================================
  // MENUNGGU INPUT JARAK NOMINAL
  // ==================================

  if (menungguInput) {

    if (Serial.available()) {

      String input = Serial.readStringUntil('\n');
      input.trim();

      float nilai = input.toFloat();

      if (nilai <= 0 || input.length() == 0) {
        Serial.println("Input tidak valid!");
        Serial.println("Masukkan jarak nominal (cm):");
        return;
      }

      jarakNominal = nilai;

      Serial.println();
      Serial.println("=== PENGUKURAN DIMULAI ===");

      Serial.print("Jarak nominal: ");
      Serial.print(jarakNominal, 2);
      Serial.println(" cm");

      roiSize = 2;

      distanceSensor.setROI(roiSize, roiSize, 199);
      distanceSensor.startRanging();

      waktuROI = millis();

      pengukuranAktif = true;
      menungguInput = false;

      Serial.println("ROI 2 x 2");
    }

    return;
  }

  // ==================================
  // MEMBACA HASIL PENGUKURAN
  // ==================================

  if (distanceSensor.checkForDataReady()) {

    int jarak = distanceSensor.getDistance();

    distanceSensor.clearInterrupt();

    Serial.print("Nominal: ");
    Serial.print(jarakNominal, 2);
    Serial.print(" cm | ROI: ");
    Serial.print(roiSize);
    Serial.print(" x ");
    Serial.print(roiSize);
    Serial.print(" | Jarak: ");
    Serial.print(jarak);
    Serial.print(" mm");

    Serial.print(" | Selisih: ");
    Serial.print(jarak - jarakNominal * 10);
    Serial.println(" mm");
  }

  // ==================================
  // PERGANTIAN ROI SETIAP 1 DETIK
  // ==================================

  if (millis() - waktuROI >= 1000) {

    roiSize++;

    if (roiSize > roiMax) {

      distanceSensor.stopRanging();

      pengukuranAktif = false;
      menungguInput = true;

      Serial.println();
      Serial.println("=== SIKLUS SELESAI ===");
      Serial.println("Masukkan jarak nominal berikutnya (cm):");

      return;
    }

    distanceSensor.stopRanging();

    distanceSensor.setROI(roiSize, roiSize, 199);

    distanceSensor.startRanging();

    waktuROI = millis();

    Serial.print("Ganti ROI: ");
    Serial.print(roiSize);
    Serial.print(" x ");
    Serial.println(roiSize);
  }
}
