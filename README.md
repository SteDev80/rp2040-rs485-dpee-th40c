# RP2040 Zero USB-RS485 bridge per DPEE TH40C

Questo progetto contiene lo sketch Arduino caricato sulla RP2040 Zero per usarla come ponte USB-RS485.

## File principali

- `rp2040_rs485_bridge/rp2040_rs485_bridge.ino`: sketch Arduino.
- `output/pdf/rp2040_rs485_bridge_riepilogo.pdf`: riepilogo con codice, schema di cablaggio e configurazione QModMaster.

## Configurazione

- USB verso PC: `COM10`, sketch a `115200`.
- RS485 verso contatore: `9600 8N1`.
- Modbus: RTU, funzione `03 Read Holding Registers`.
- Registro di prova mese scorso: `0x8410` (`33808` decimale), quantita `2`, formato `Float`, endian `Big`.

## Cablaggio base

- RP2040 `GP0/TX` -> MAX485 `DI`.
- RP2040 `GP1/RX` <- MAX485 `RO`.
- RP2040 `GP2` -> MAX485 `DE` e `/RE` uniti.
- RP2040 `3V3` -> MAX485 `VCC`.
- RP2040 `GND` -> MAX485 `GND`.
- MAX485 `A/B` -> contatore TH40C `A/B`.

Alimentare preferibilmente il MAX485 a 3.3 V. Se alimentato a 5 V, proteggere il pin `RO` verso la RP2040 perche la RP2040 non e 5 V tolerant.
