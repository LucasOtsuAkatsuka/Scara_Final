#include "recalibracao.h"

void Recalibracao::begin(int pinSwitch1, int pinSwitch2) {
    _pinSwitch1 = pinSwitch1;
    _pinSwitch2 = pinSwitch2;
    pinMode(_pinSwitch1, INPUT_PULLUP);
    pinMode(_pinSwitch2, INPUT_PULLUP);
}

bool Recalibracao::recalibrar(Cinematica* braco) {
    Serial.println("iniciando recalibracao");
    braco->goToXY(445, 0);

    if (digitalRead(_pinSwitch1) == LOW && digitalRead(_pinSwitch2) == LOW)
    {
        braco_1_recalibrado = true;
        braco_2_recalibrado = true;
    }
    
    while (!(braco_1_recalibrado && braco_2_recalibrado))
    {
        Serial.println("sw1" + String(digitalRead(_pinSwitch1)) + " sw2 " + String(digitalRead(_pinSwitch2)));
        if(!braco_1_recalibrado)
        {
            braco->moveSteps(1, -50);
        }
        if(!braco_2_recalibrado)
        {
            braco->moveSteps(2, -50);
        }
        if(digitalRead(_pinSwitch1) == LOW)
        {
            braco_1_recalibrado = true;
        }

        if(digitalRead(_pinSwitch2) == LOW){
            braco_2_recalibrado = true;
        }
    }
    

    braco->setOrigin();
    Serial.println("recalibracao concluida");
    braco_1_recalibrado = false;
    braco_2_recalibrado = false;
    return true;

}