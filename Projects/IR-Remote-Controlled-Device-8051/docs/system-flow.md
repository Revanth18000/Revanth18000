# System flow

```mermaid
flowchart TD
 A[Power on] --> B[Initialize 8051, timer and INT0]
 B --> C[Wait for IR falling edge]
 C --> D[Measure pulse intervals]
 D --> E{Complete valid NEC frame?}
 E -- No --> C
 E -- Yes --> F[Check address and command complements]
 F --> G{Command matches ON or OFF?}
 G -- ON --> H[Activate relay driver]
 G -- OFF --> I[Deactivate relay driver]
 G -- Other --> C
 H --> C
 I --> C
```
