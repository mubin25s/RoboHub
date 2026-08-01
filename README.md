# 🤖 Arduino Robotics Library

A complete, production-ready collection of Arduino sketches for sensors, actuators, displays, audio/video peripherals, and real-world combination projects.

---

## 📁 Folder Structure

```
Robotics/
├── Sensors/
│   ├── Rain_Sensor/                  FC-37 / YL-83 rain module
│   ├── Fire_Sensor/                  IR flame sensor (KY-026)
│   ├── Gas_Sensor/                   MQ-2 gas sensor
│   ├── Soil_Moisture_Sensor/         Resistive / capacitive module
│   ├── Temperature_Humidity_DHT/     DHT11 / DHT22
│   ├── Ultrasonic_HC_SR04/           HC-SR04 distance sensor
│   ├── PIR_Motion_Sensor/            HC-SR501 PIR
│   ├── Light_LDR_Sensor/             LDR photoresistor
│   ├── Water_Level_Sensor/           Analog water depth sensor
│   ├── Sound_Sensor/                 KY-038 / LM393 mic
│   └── IR_Obstacle_Sensor/           IR obstacle module
│
├── Camera/
│   ├── OV7670_Camera/                OV7670 + Mega (ASCII art output)
│   └── ESP32_CAM_Stream/             ESP32-CAM WiFi MJPEG stream
│
├── Microphone/
│   ├── MAX9814_Microphone/           Auto-gain amp + clap detect
│   └── KY038_FFT_Microphone/         FFT frequency analysis
│
├── Speaker/
│   ├── Passive_Buzzer_Speaker/       Melodies, siren, morse
│   └── DFPlayer_Mini_MP3/            DFPlayer Mini MP3 module
│
├── Display/
│   ├── LCD_I2C_16x2/                 16×2 LCD via PCF8574 I2C
│   ├── OLED_SSD1306_128x64/          0.96" OLED 4-demo animator
│   └── TFT_ST7735_128x160/           1.8" TFT with particle engine
│
├── Motors/
│   ├── DC_Motor_L298N/               Dual DC motor + robot movement
│   ├── Servo_Motor/                  SG90/MG996R smooth control
│   └── Stepper_Motor_A4988/          A4988/DRV8825 stepper driver
│
├── Lights/
│   ├── LED_Single/                   Blink, fade, heartbeat, morse
│   ├── RGB_LED/                      HSV/RGB + rainbow + candle
│   └── NeoPixel_WS2812B/             WS2812B strip 12+ effects
│
└── Combinations/
    ├── Smart_Fire_Alarm/             Fire + Gas + Buzzer + LED + LCD
    ├── Smart_Plant_Watering/         Soil + Water + Pump + LED + LCD
    ├── Motion_Security_Light/        PIR + LDR + NeoPixel + OLED
    ├── Obstacle_Avoiding_Robot/      Ultrasonic + L298N + RGB + Buzzer
    ├── Weather_Station/              DHT22 + Rain + LDR + OLED (3 screens)
    └── Voice_Activated_Servo/        Microphone clap → Servo + LCD
```

---

## 🧰 Required Libraries

Install all via **Arduino IDE → Sketch → Include Library → Manage Libraries**

| Library | Author | Used In |
|---|---|---|
| `DHT sensor library` | Adafruit | Temperature_Humidity_DHT, Weather_Station |
| `Adafruit Unified Sensor` | Adafruit | (dependency of DHT) |
| `LiquidCrystal_I2C` | Frank de Brabander | LCD_I2C_16x2, Smart_Fire_Alarm, Smart_Plant_Watering, Voice_Activated_Servo |
| `Adafruit SSD1306` | Adafruit | OLED_SSD1306, Motion_Security_Light, Weather_Station |
| `Adafruit GFX Library` | Adafruit | SSD1306, TFT |
| `Adafruit ST7735 and ST7789 Library` | Adafruit | TFT_ST7735_128x160 |
| `Adafruit NeoPixel` | Adafruit | NeoPixel_WS2812B, Motion_Security_Light |
| `DFRobotDFPlayerMini` | DFRobot | DFPlayer_Mini_MP3 |
| `arduinoFFT` | kosme | KY038_FFT_Microphone |

---

## ⚡ Key Wiring Notes

| Component | Power | Notes |
|---|---|---|
| OV7670 Camera | **3.3V only** | 5V will destroy it |
| ESP32-CAM | 5V external | Not from Arduino 5V pin |
| WS2812B Strip | External 5V PSU | 60mA/LED at full white |
| L298N Motor Driver | 7–35V motor side | Share GND with Arduino |
| A4988 Stepper | 8–35V motor side | Set Vref before powering motor! |
| MQ-2 Gas Sensor | 5V | Allow 2–3 min warm-up |
| DFPlayer RX pin | — | **Must use 1kΩ resistor** on RX line |

---

## 📡 Serial Command Reference

Most sketches are controlled via the **Arduino Serial Monitor** (set baud rate as specified in each sketch).

| Sketch | Commands |
|---|---|
| DC_Motor_L298N | `f`=fwd, `b`=back, `l`=left, `r`=right, `s`=stop, `d`=demo |
| Servo_Motor | `0`–`9`=angle, `s`=sweep, `w`=wave, `c`=centre |
| LED_Single | `1`–`6`=effects, `h`=on, `l`=off, `M<text>`=Morse |
| RGB_LED | `r/g/b/w/o/y/c/m`, `R`=rainbow, `C`=candle, `RGB 255,0,128` |
| NeoPixel_WS2812B | `R`=rainbow, `F`=fire, `K`=KITT, `P`=police, `S`=sparkle |
| Passive_Buzzer_Speaker | `1–5`=sounds, `m`=Mario theme |
| DFPlayer_Mini_MP3 | `p`=play/pause, `n`=next, `b`=back, `+/-`=volume |
| OV7670_Camera | `s`=snapshot (ASCII art), `b`=raw bytes |

---

## 🔗 Combination Projects Summary

| Project | Sensors | Actuators | Output |
|---|---|---|---|
| Smart Fire Alarm | Fire, Gas | Buzzer, LEDs | LCD alert |
| Smart Plant Watering | Soil, Water Level | Relay/Pump, LEDs | LCD status |
| Motion Security Light | PIR, LDR | NeoPixel, Buzzer | OLED + auto lights |
| Obstacle Avoiding Robot | Ultrasonic | Dual DC Motors, RGB | Buzzer alerts |
| Weather Station | DHT22, Rain, LDR | — | OLED 3-screen dashboard |
| Voice Activated Servo | Microphone | Servo | LCD feedback |
