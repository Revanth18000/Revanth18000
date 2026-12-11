# System flow

```mermaid
flowchart TD
 A[Power on] --> B[Initialize AT89S52 and LCD]
 B --> C[Start ADC0804 conversion]
 C --> D[Wait for INTR]
 D --> E[Read ADC data]
 E --> F[Average samples]
 F --> G[Apply ACS712 offset and sensitivity]
 G --> H[Display current on LCD]
 H --> C
```
