# Space-shot per Arduino IDE

Apri [`SpaceShot/SpaceShot.ino`](SpaceShot/SpaceShot.ino) con Arduino IDE 2.x. `SpaceShot` è la cartella dello sketch e contiene il file `.ino` con lo stesso nome; i sorgenti modulari sono nella sottocartella `src/`, compilata ricorsivamente da Arduino IDE moderno.

## Struttura

```text
esp32/
├── README.md
├── tools/
│   └── convert_assets.py
└── SpaceShot/
    ├── SpaceShot.ino
    └── src/
        ├── Assets.cpp / Assets.h
        ├── BoardConfig.h
        ├── Display.cpp / Display.h
        ├── Game.cpp / Game.h
        ├── Input.cpp / Input.h
        └── Vector2.h
```

## Preparare Arduino IDE

1. In Arduino IDE, aggiungi l'URL Espressif per Boards Manager: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`.
2. Da **Boards Manager**, installa **esp32 by Espressif Systems**. Seleziona un target ESP32-S3 appropriato (ad esempio `ESP32S3 Dev Module`) e imposta flash da 16 MB e PSRAM octal secondo le opzioni esposte dal core e il modulo effettivo.
3. Da **Library Manager**, installa **Adafruit GFX Library** e **Adafruit ST7735 and ST7789 Library**. Installa anche **Adafruit BusIO** se Library Manager non lo aggiunge automaticamente come dipendenza.
4. Apri `SpaceShot/SpaceShot.ino`, seleziona la scheda e la porta seriale, quindi usa **Verify** o **Upload**.

`Arduino.h`, SPI e le API GPIO provengono dal core ESP32; non sono librerie esterne da installare separatamente. La cartella non dipende più da PlatformIO.

## Configurazione hardware da completare

I pin in `SpaceShot/src/BoardConfig.h` sono inizializzati a `-1`; così lo sketch compila senza assegnare collegamenti inventati, ma display e input rimangono inattivi. Dopo aver verificato lo schema della scheda e del display, impostare:

- display: `DISPLAY_SCK_PIN`, `DISPLAY_MOSI_PIN`, `DISPLAY_MISO_PIN` (può restare `-1` se non usato), `DISPLAY_CS_PIN`, `DISPLAY_DC_PIN`, `DISPLAY_RST_PIN` (può restare `-1` se il reset non è controllato dal software);
- pulsanti: `BUTTON_LEFT_PIN`, `BUTTON_RIGHT_PIN`, `BUTTON_SHOOT_PIN`, `BUTTON_ACTIVE_LEVEL` (`LOW` o `HIGH`) e `BUTTON_INPUT_MODE` (`INPUT`, `INPUT_PULLUP` o `INPUT_PULLDOWN`) secondo il circuito reale.

Non c'è un pinout predefinito. Verificare anche la modalità SPI, la compatibilità elettrica, la gestione del reset e l'orientamento del pannello. Il codice inizia da `setRotation(0)`; va confermato sul display collegato. Verificare nel menu della scheda anche la modalità flash/PSRAM supportata dal modulo ESP32-S3 N16R8 effettivo.

## Asset

Gli sprite sono incorporati come array RGB565 `PROGMEM`, quindi non richiedono filesystem o SD. Se cambiano i PNG sorgenti, dalla root del repository eseguire:

```sh
python esp32/tools/convert_assets.py
```

Lo script usa solo la libreria standard Python e genera `SpaceShot/src/Assets.cpp`.

## Porting e note tecniche

Sono mantenuti movimento orizzontale, velocità, spawn, linea di tiro, doppi proiettili nemici, tre vite e Game Over. I timer conteggiati in frame nella versione Python equivalgono a 20/60 s per il giocatore e 120/60 s per i nemici. Il delta time si basa su `micros()` e le collisioni rimuovono entità attraversando i vettori all'indietro. Premere il pulsante di fuoco in Game Over ricrea lo stato iniziale completo.

Gli array degli asset occupano circa 159 kB di flash; non viene mantenuto un framebuffer RGB565 in RAM. I vettori riservano capacità iniziale per le quantità previste di entità e vengono riutilizzati nei restart. Il rendering ridisegna lo sfondo e invia gli sprite a intervalli di pixel opachi, riducendo le finestre SPI rispetto a una scrittura per pixel. La frequenza effettiva dipende dal pannello, dal cablaggio e dal core: misurarla sulla scheda.

L'input GPIO è essenziale e non include debounce. Livello, pull-up/pull-down e comportamento del pulsante di riavvio richiedono verifica con i pulsanti realmente collegati.
