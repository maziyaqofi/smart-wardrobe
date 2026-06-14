import { initializeApp } from "https://www.gstatic.com/firebasejs/10.12.2/firebase-app.js";
import { getDatabase, ref, onValue, query, limitToLast } from "https://www.gstatic.com/firebasejs/10.12.2/firebase-database.js";

const firebaseConfig = {
  apiKey: "AIzaSyAzOWIE4-5O_ruYuFIL9Zu7PuheDYWnuuA",
  authDomain: "smart-wardrobe-iot.firebaseapp.com",
  databaseURL: "https://smart-wardrobe-iot-default-rtdb.asia-southeast1.firebasedatabase.app",
  projectId: "smart-wardrobe-iot",
  storageBucket: "smart-wardrobe-iot.firebasestorage.app",
  messagingSenderId: "675635351794",
  appId: "1:675635351794:web:ddae438bb5cf38648cc06b"
};

const app = initializeApp(firebaseConfig);
const database = getDatabase(app);

const temperatureEl = document.getElementById("temperature");
const humidityEl = document.getElementById("humidity");
const statusEl = document.getElementById("status");
const recommendationEl = document.getElementById("recommendation");
const statusIconEl = document.getElementById("statusIcon");
const historyTempEl = document.getElementById("historyTemp");
const historyHumEl = document.getElementById("historyHum");
const gaugeDot = document.getElementById("gaugeDot");

const smartWardrobeRef = ref(database, "smartWardrobe");
const historyRef = query(ref(database, "history"), limitToLast(10));
const historyTable = document.querySelector(".history-table");

const gaugeProgress = document.getElementById("gaugeProgress");

onValue(smartWardrobeRef, (snapshot) => {
  const data = snapshot.val();
  if (!data) return;

  const temp = Number(data.temperature).toFixed(1);
  const hum = Number(data.humidity).toFixed(1);

  temperatureEl.textContent = temp;
  humidityEl.textContent = hum;
  statusEl.textContent = formatStatus(data.status);
  recommendationEl.textContent = formatRecommendation(data.recommendation);

  historyTempEl.textContent = `${temp}°C`;
  historyHumEl.textContent = `${hum}%`;

  updateStatusIcon(data.status);
  updateGaugeDot(Number(data.temperature));
  updateGauge(temp);
});

function updateGauge(temp) {

  const min = 13;
  const max = 45;

  let percentage =
    (temp - min) / (max - min);

  percentage =
    Math.max(0, Math.min(1, percentage));

  const circumference = 377;

  gaugeProgress.style.strokeDashoffset =
    circumference * (1 - percentage);
}

function formatStatus(status) {
  if (status === "SAFE") return "Safe";
  if (status === "WARNING") return "Humid Warning";
  if (status === "TOO HUMID") return "Too Humid";
  return status;
}

function formatRecommendation(recommendation) {
  if (recommendation === "Condition Good") return "Condition Good";
  if (recommendation === "Improve Air") return "Improve air circulation";
  if (recommendation === "Mold Risk") return "Mold risk detected";
  return recommendation;
}

function updateStatusIcon(status) {
  if (status === "SAFE") {
    statusIconEl.textContent = "✅";
  } else if (status === "WARNING") {
    statusIconEl.textContent = "⚠️";
  } else {
    statusIconEl.textContent = "🚨";
  }
}

function updateGaugeDot(temp) {
  const minTemp = 13;
  const maxTemp = 45;

  let percentage = (temp - minTemp) / (maxTemp - minTemp);
  percentage = Math.max(0, Math.min(1, percentage));

  const angle = 210 - percentage * 240;
  const radius = 130;
  const centerX = 155;
  const centerY = 155;

  const x = centerX + radius * Math.cos((angle * Math.PI) / 180);
  const y = centerY - radius * Math.sin((angle * Math.PI) / 180);

  gaugeDot.style.left = `${x - 18}px`;
  gaugeDot.style.top = `${y - 18}px`;
}

onValue(historyRef, (snapshot) => {
  const data = snapshot.val();

  if (!data) {
    historyTable.innerHTML = "<p>No history data yet</p>";
    return;
  }

  const historyArray = Object.values(data).reverse();

  historyTable.innerHTML = "";

  historyArray.forEach((item) => {
    const row = document.createElement("div");
    row.className = "history-row";

    row.innerHTML = `
      <span>${formatStatus(item.status)}</span>
      <span>${item.timestamp}</span>
      <span>${Number(item.temperature).toFixed(1)}°C</span>
      <span>${Number(item.humidity).toFixed(1)}%</span>
    `;

    historyTable.appendChild(row);
  });
});