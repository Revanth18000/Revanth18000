# System flow

```mermaid
flowchart TD
 A[Power on] --> B[Configure I/O and serial]
 B --> C[Sensor warm-up]
 C --> D[Read MQ-3 analog value]
 D --> E{Value >= calibrated threshold?}
 E -- Yes --> F[Activate alert and relay lock]
 E -- No --> G[Deactivate alert and release demo lock]
 F --> H[Log reading]
 G --> H
 H --> D
```
