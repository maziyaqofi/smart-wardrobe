# Smart Wardrobe IoT

### Smart Monitoring System for Wardrobe Temperature and Humidity

<p align="center">
  <img src="./images/try2.jpeg" alt="Smart Wardrobe IoT Prototype" width="700">
</p>

<p align="center">
  An IoT-based monitoring system designed to monitor temperature and humidity inside a wardrobe in real time.
</p>

<p align="center">
  <strong>ESP32 • DHT22 • OLED • Firebase • Web Dashboard</strong>
</p>

---

## 📌 Overview

**Smart Wardrobe IoT** is an Internet of Things (IoT) prototype designed to monitor the environmental conditions inside a wardrobe, particularly **temperature and humidity**.

Excessive humidity and temperature inside a wardrobe can contribute to unpleasant odors, mold growth, and potential damage to clothing. This project provides a simple monitoring solution that allows users to observe wardrobe conditions both locally and remotely.

The system uses an **ESP32** as the main controller. A **DHT22 sensor** measures temperature and humidity, while an **OLED display** and **LED indicators** provide local feedback.

The collected data is transmitted through Wi-Fi to **Firebase Realtime Database** and then displayed on a web-based dashboard.

---

## 🎯 Project Goals

The main objectives of this project are:

- Monitor wardrobe temperature in real time.
- Monitor wardrobe humidity in real time.
- Classify environmental conditions into different status levels.
- Provide visual feedback through LEDs.
- Display sensor readings directly on an OLED screen.
- Store environmental data in a cloud database.
- Provide a web dashboard for remote monitoring.
- Build a simple and affordable IoT prototype.

---

## ✨ Features

### Environmental Monitoring

- 🌡️ Real-time temperature monitoring
- 💧 Real-time humidity monitoring
- 📊 Monitoring history
- 🕒 Timestamped environmental data

### Local Monitoring

- 📟 OLED display
- 🟢 Green LED for SAFE
- 🟡 Yellow LED for WARNING
- 🔴 Red LED for DANGER

### Cloud & Web

- 📡 ESP32 Wi-Fi connectivity
- ☁️ Firebase Realtime Database
- 🔐 Firebase Authentication
- 💻 Web-based monitoring dashboard
- 🔄 Real-time data updates

---

# 🏗️ System Architecture

The Smart Wardrobe IoT system consists of several interconnected components.

```text
                    ┌──────────────┐
                    │    DHT22     │
                    │ Temperature  │
                    │   Humidity   │
                    └──────┬───────┘
                           │
                           ▼
                    ┌──────────────┐
                    │    ESP32     │
                    │Main Controller│
                    └──────┬───────┘
                           │
             ┌─────────────┼─────────────┐
             │             │             │
             ▼             ▼             ▼
       ┌──────────┐  ┌──────────┐  ┌──────────┐
       │   OLED   │  │   LEDs   │  │   Wi-Fi  │
       │ Display  │  │  Status  │  │Connection│
       └──────────┘  └──────────┘  └─────┬────┘
                                         │
                                         ▼
                                ┌─────────────────┐
                                │    Firebase     │
                                │ Realtime Database│
                                └────────┬────────┘
                                         │
                                         ▼
                                ┌─────────────────┐
                                │  Web Dashboard  │
                                │Remote Monitoring│
                                └─────────────────┘