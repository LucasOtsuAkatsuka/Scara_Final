#include <Arduino.h>
#include "Garra.h"
#include "Cinematica.h"
#include "recalibracao.h"
#include "infravermelho.h"

#define DEF_DIR11  3
#define DEF_STEP11 2
#define DEF_DIR12  5
#define DEF_STEP12 4
#define DEF_EN    8
#define pinSw_1 42
#define pinSw_2 40
#define pinSensorCaneta 50
#define pinControlServo_1 48
#define pinControlServo_2 24
// #define botao1 40
// #define botao2 42

Garra garraAF;
Garra garraSD;
Cinematica braco1(DEF_STEP11, DEF_DIR11, DEF_STEP12, DEF_DIR12, DEF_EN);
Recalibracao recalibracao;
Infravermelho sensorCaneta;

String command = "default";
 String estado = "inicio";
 bool cicloFinalizado = false;

void setup() {
   delay(10000);
   Serial.begin(9600);
   garraAF.begin(pinControlServo_1, pinTRIG, pinECHO, 1);
   garraSD.begin(pinControlServo_2, pinTRIG, pinECHO, 2);
   braco1.begin(true);
   sensorCaneta.begin(pinSensorCaneta);
   recalibracao.begin(pinSw_1, pinSw_2);
   if(recalibracao.recalibrar(&braco1))
   {
    Serial.println("ArduinoOK1");
   }
}

void loop()
{
    if(garraAF.distancia() < 8.00)
    {
        Serial.println("SensorPresenca1");
    }else {
        Serial.println("SensorPresenca0");
    }
    if(sensorCaneta.detected())
    {
        Serial.println("SensorCaneta1");
    }
    else {
        Serial.println("SensorCaneta0");
    }
    if(Serial.available() > 0)
    {
        command = Serial.readStringUntil('\n');
        command.trim();
    }
    if(command == "MoveBraco1")
    {
        braco1.goToIndex(2);
        Serial.println("BracoEmPosicao1");
    }
    else if(command == "MoveBraco2"){
        braco1.goToIndex(1);
        Serial.println("BracoEmPosicao2");
    }else if (command == "MoveBraco3"){
        braco1.goToIndex(3);
        Serial.println("BracoEmPosicao3");
    }else if (command == "MotorGarra1")
    {
        garraAF.fechar(true);
    }else if (command == "MotorGarra2")
    {
        garraAF.abrir(true);
    }
    if (command == "MotorAlavanca1")
    {
        garraSD.subir(true);
    }
    if (command == "MotorAlavanca2")
    {
        garraSD.descer(true);
    }

    command = "default";
    delay(500);
} 