#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include <Bounce.h>
#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioPlaySdWav           playSdWav1;     //xy=119.75,229.75
AudioPlaySdWav           playSdWav2;     //xy=119.75,310.75
AudioFilterStateVariable filter1;        //xy=275.75,161.75
AudioFilterStateVariable filter2;        //xy=294.75,276.75
AudioMixer4              mixer1;         //xy=486.75000762939453,294.75000381469727
AudioMixer4              mixer2;         //xy=499.75,168.75
AudioMixer4              mixer3;         //xy=677,200.75
AudioOutputI2S           i2s1;           //xy=864.2000846862793,209.20001602172852
AudioConnection          patchCord1(playSdWav1, 0, filter1, 0);
AudioConnection          patchCord2(playSdWav2, 0, filter2, 0);
AudioConnection          patchCord3(filter1, 0, mixer2, 0);
AudioConnection          patchCord4(filter1, 1, mixer2, 1);
AudioConnection          patchCord5(filter1, 2, mixer2, 2);
AudioConnection          patchCord6(filter2, 0, mixer1, 0);
AudioConnection          patchCord7(filter2, 1, mixer1, 1);
AudioConnection          patchCord8(filter2, 2, mixer1, 2);
AudioConnection          patchCord9(mixer1, 0, mixer3, 3);
AudioConnection          patchCord10(mixer2, 0, mixer3, 0);
AudioConnection          patchCord11(mixer3, 0, i2s1, 0);
AudioConnection          patchCord12(mixer3, 0, i2s1, 1);
AudioControlSGTL5000     sgtl5000_1;     //xy=258.75,424.75
// GUItool: end automatically generated code

// Use these with the Teensy Audio Shield
#define SDCARD_CS_PIN    10
#define SDCARD_MOSI_PIN  7   // Teensy 4 ignores this, uses pin 11
#define SDCARD_SCK_PIN   14  // Teensy 4 ignores this, uses pin 13

Bounce button0 = Bounce(5, 15);
Bounce button1 = Bounce(6, 15);
Bounce button2 = Bounce(32, 15);

void setup() {
  pinMode(5, INPUT_PULLUP);
  pinMode(6, INPUT_PULLUP);
  pinMode(32, INPUT_PULLUP);
  Serial.begin(9600);
  AudioMemory(12);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.5);
  SPI.setMOSI(SDCARD_MOSI_PIN);
  SPI.setSCK(SDCARD_SCK_PIN);
  if (!(SD.begin(SDCARD_CS_PIN))) {
    while (1) {
      Serial.println("Unable to access the SD card");
      delay(500);
    }

  mixer1.gain(0, 0.0);  
  mixer1.gain(1, 1.0);  // default to hearing band-pass signal
  mixer1.gain(2, 0.0);
  mixer1.gain(3, 0.0);
  mixer2.gain(0, 0.0);
  mixer2.gain(1, 1.0);
  mixer2.gain(2, 0.0);
  mixer2.gain(3, 0.0);
  delay(1000);
  }
}

void loop() {
  if (playSdWav1.isPlaying() == false) {
    Serial.println("Start playing 1");
    playSdWav1.play("SDTEST2.WAV");
    delay(10); // wait for library to parse WAV info
  }
  if (playSdWav2.isPlaying() == false) {
    Serial.println("Start playing 2");
    playSdWav2.play("SDTEST4.WAV");
    delay(10); // wait for library to parse WAV info
  }
  button0.update();
  button1.update();
  button2.update();
  
  if (button0.fallingEdge()) {
    Serial.println("Low Pass Signal");
    mixer1.gain(0, 1.0);  // hear low-pass signal
    mixer1.gain(1, 0.0);
    mixer1.gain(2, 0.0);
    mixer2.gain(0, 1.0);
    mixer2.gain(1, 0.0);
    mixer2.gain(2, 0.0);
  }
  if (button1.fallingEdge()) {
    Serial.println("Band Pass Signal");
    mixer1.gain(0, 0.0);
    mixer1.gain(1, 1.0);  // hear low-pass signal
    mixer1.gain(2, 0.0);
    mixer2.gain(0, 0.0);
    mixer2.gain(1, 1.0);
    mixer2.gain(2, 0.0);
  }
  if (button2.fallingEdge()) {
    Serial.println("High Pass Signal");
    mixer1.gain(0, 0.0);
    mixer1.gain(1, 0.0);
    mixer1.gain(2, 1.0);  // hear low-pass signal
    mixer2.gain(0, 0.0);
    mixer2.gain(1, 0.0);
    mixer2.gain(2, 1.0);
    
  }
  // uncomment this code to allow Knob A3 to pan between songs
  
  int knob = analogRead(A16);  // knob = 0 to 1023
  float gain1 = (float)knob / 1023.0;
  float gain2 = 1.0 - gain1;
  mixer1.gain(0, gain1);
  mixer1.gain(1, gain2);
  mixer2.gain(0, gain1);
  mixer2.gain(1, gain2);
  
  int knob2 = analogRead(A17);
  int knob3 = analogRead(A13);
  // quick and dirty equation for exp scale frequency adjust
  float freq =  expf((float)knob2 / 150.0) * 10.0 + 80.0;
  
  filter1.frequency(freq);
  Serial.print("frequency = ");
  Serial.println(freq);
  delay(200);
}
