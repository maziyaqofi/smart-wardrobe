# Smart Wardrobe IoT

### Smart Monitoring System for Wardrobe Temperature and Humidity

Smart Wardrobe IoT is an Internet of Things (IoT) prototype designed to monitor the temperature and humidity inside a wardrobe in real time.

The system uses an ESP32 as the main controller, a DHT22 sensor to measure temperature and humidity, an OLED display for local monitoring, LED indicators for environmental status, and Firebase Realtime Database to store monitoring data.

A web dashboard is also provided to visualize the environmental conditions remotely.

---

## Overview

Wardrobes can become too humid or too hot, which may contribute to unpleasant odors, mold growth, and potential damage to clothing.

This project was developed as a simple IoT monitoring solution that can detect environmental changes inside a wardrobe and provide an easy-to-understand status indicator.

The system monitors:

- Temperature
- Humidity
- Environmental status
- Recommendations
- Monitoring history

The collected data is sent from the ESP32 to Firebase and displayed on a web dashboard in real time.

---

## Features

- 🌡️ Real-time temperature monitoring
- 💧 Real-time humidity monitoring
- 🟢 SAFE / 🟡 WARNING / 🔴 DANGER status classification
- 📟 OLED local display
- 💡 RGB-style environmental indication using green, yellow, and red LEDs
- ☁️ Firebase Realtime Database integration
- 📊 Web-based monitoring dashboard
- 🕒 Timestamped monitoring history
- 🔌 ESP32 Wi-Fi connectivity

---

## System Architecture

The system follows this data flow:

```text
              ┌─────────────┐
              │   DHT22     │
              │ Temperature │
              │  Humidity   │
              └──────┬──────┘
                     │
                     ▼
              ┌─────────────┐
              │    ESP32    │
              │ Main Control│
              └──────┬──────┘
                     │
          ┌──────────┼──────────┐
          │          │          │
          ▼          ▼          ▼
      ┌───────┐  ┌───────┐  ┌──────────┐
      │ OLED  │  │  LED  │  │ Firebase │
      │Display│  │Status │  │   RTDB   │
      └───────┘  └───────┘  └────┬─────┘
                                  │
                                  ▼
                           ┌────────────┐
                           │    Web     │
                           │ Dashboard  │
                           └────────────┘