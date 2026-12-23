flowchart TD
    A[LDR Sensor] --> B[ESP32]
    B --> C[LED Control]
    B --> D[Wi-Fi]
    D --> E[MQTT Broker]
    E --> F[Web Dashboard]
    F --> G[Live Sensor Readings]
