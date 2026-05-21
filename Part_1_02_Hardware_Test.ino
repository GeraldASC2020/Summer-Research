// Advanced Microcontroller-based Audio Workshop
//
// http://www.pjrc.com/store/audio_tutorial_kit.html
// https://hackaday.io/project/8292-microcontroller-audio-workshop-had-supercon-2015
// 
// Part 1-2: Test Hardware
//
// Simple beeping is pre-loaded on the Teensy, so
// it will create sound and print info to the serial
// monitor when plugged into a PC.
//
// This program is supposed to be pre-loaded before
// the workshop, so Teensy+Audio will beep when
// plugged in.

#include <Audio.h>
#include <Wire.h>
#include <SD.h>
#include <SPI.h>
#include <SerialFlash.h>
#include <Bounce.h>

AudioSynthWaveform    waveform1;
AudioOutputI2S        i2s1;
AudioConnection       patchCord1(waveform1, 0, i2s1, 0);
AudioConnection       patchCord2(waveform1, 0, i2s1, 1);
AudioControlSGTL5000  sgtl5000_1;

Bounce button0 = Bounce(5, 15);
Bounce button1 = Bounce(6, 15);
Bounce button2 = Bounce(32, 15);

int count=1;
int a17history=0, a16history=0, a13history=0;

void setup() {
  AudioMemory(10);
  pinMode(5, INPUT_PULLUP);
  pinMode(6, INPUT_PULLUP);
  pinMode(32, INPUT_PULLUP);
  Serial.begin(115200);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.3);
  waveform1.begin(WAVEFORM_SINE);
  delay(1000);
  button0.update();
  button1.update();
  button2.update();
  a17history = analogRead(A17);
  a16history = analogRead(A16);
  a13history = analogRead(A13);
}




void loop() {
  Serial.print("Beep #");
  Serial.println(count);
  count = count + 1;
  waveform1.frequency(440);
  waveform1.amplitude(0.9);
  wait(250);
  waveform1.amplitude(0);
  wait(1750);
}

void wait(unsigned int milliseconds)
{
  elapsedMillis msec=0;

  while (msec <= milliseconds) {
    button0.update();
    button1.update();
    button2.update();
    if (button0.fallingEdge()) Serial.println("Button (pin 5) Press");
    if (button1.fallingEdge()) Serial.println("Button (pin 6) Press");
    if (button2.fallingEdge()) Serial.println("Button (pin 7) Press");
    if (button0.risingEdge()) Serial.println("Button (pin 5) Release");
    if (button1.risingEdge()) Serial.println("Button (pin 6) Release");
    if (button2.risingEdge()) Serial.println("Button (pin 7) Release");
    int a17 = analogRead(A17);
    int a16 = analogRead(A16);
    int a13 = analogRead(A13);
    if (a17 > a17history + 50 || a17 < a17history - 50) {
      Serial.print("Knob (pin A17) = ");
      Serial.println(a17);
      a17history = a17;
    }
    if (a16 > a16history + 50 || a16 < a16history - 50) {
      Serial.print("Knob (pin A16) = ");
      Serial.println(a16);
      a16history = a16;
    }
    if (a13 > a13history + 50 || a13 < a13history - 50) {
      Serial.print("Knob (pin A13) = ");
      Serial.println(a13);
      a13history = a13;
    }
  }
}


