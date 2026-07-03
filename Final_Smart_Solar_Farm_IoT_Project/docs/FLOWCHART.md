# Flowchart

```mermaid
flowchart TD
A[Start ESP32] --> B[Initialize OLED, PCF8574, pins]
B --> C[Read buttons and sensors]
C --> D{Flood or water danger?}
D -- Yes --> E[Relay OFF + Flood LED + SMS/App mock]
D -- No --> F{Fence voltage low?}
F -- Yes --> G[Relay OFF + Wire-cut LED + SMS/App mock]
F -- No --> H{Battery low?}
H -- Yes --> I[Relay OFF + Battery alert]
H -- No --> J[Relay ON safe condition]
J --> K{Motion + near + class + side?}
K -- Yes --> L[Side LED ON + buzzer deterrence]
K -- No --> M[Monitor only]
L --> N[OLED + Firebase JSON + GPS mock]
M --> N
E --> N
G --> N
I --> N
N --> C
```
