#include <Arduino.h>
#include <BLEGamepadClient.h>

#define PIN_ENABLE 27

#define LEFT_DIR 25
#define RIGHT_DIR 32

#define LEFT_STEP 26
#define RIGHT_STEP 33

#define SERVO_RIGHT_PIN 4
#define SERVO_LEFT_PIN 15

#define LED_BUILTIN 1

// SteamController controller("FE:05:36:1F:54:F2");
SteamController controller;

void setup() {
    int output_pins[] = {PIN_ENABLE, LEFT_DIR, RIGHT_DIR, LEFT_STEP, RIGHT_STEP};
    for(int i = 0; i < 5; i++) {
        pinMode(output_pins[i], OUTPUT);
    }

    digitalWrite(PIN_ENABLE, 0);

    digitalWrite(LEFT_DIR, 0);
    digitalWrite(RIGHT_DIR, 1); // whatever

    ledcSetup(0, 100000, 8);
    ledcAttachPin(RIGHT_STEP, 0);

    ledcSetup(2, 100000, 8);
    ledcAttachPin(LEFT_STEP, 2);

    ledcSetup(4, 50, 10);
    ledcAttachPin(SERVO_LEFT_PIN, 4);
    ledcWrite(4, 80); // +30

    ledcSetup(6, 50, 10);
    ledcAttachPin(SERVO_RIGHT_PIN, 6);
    ledcWrite(6, 75);

    Serial.begin(115200);

    controller.begin();
}

void loop() {
    if(!controller.isConnected()) {
        return;
    }

    SteamControlsEvent event;
    controller.read(event);

    int collectiveSpeed = event.rightTrigger * 8000;

    if(event.leftTrigger > 0) {
        collectiveSpeed = event.leftTrigger * 3000;
        digitalWrite(LEFT_DIR, 1);
        digitalWrite(RIGHT_DIR, 0); // whatever
    }else{
        digitalWrite(LEFT_DIR, 0);
        digitalWrite(RIGHT_DIR, 1); // whatever
    }

    int leftFrequency = collectiveSpeed - event.stickX * 2000;
    int rightFrequency = collectiveSpeed + event.stickX * 2000;

    Serial.printf("left: %d  right: %d\n", leftFrequency, rightFrequency);

    ledcWriteTone(0, max(0, leftFrequency));
    ledcWriteTone(2, max(0, rightFrequency));

    // ledcWrite(4, 80 - event.leftTrigger * 30);
    // ledcWrite(6, 75 + event.leftTrigger * 30);
    ledcWrite(4, 70 + event.leftPadX * 15);
    ledcWrite(6, 90 + event.rightPadX * 15);

    delay(100);
}
