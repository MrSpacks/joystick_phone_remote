# Hudební ovladač — ESP32-C3 + Joystick + BLE

Jednoduchý bezdrátový ovladač hudby a hovorů pro telefon. Připojí se přes Bluetooth a ovládá telefon jako klávesnice — přepíná skladby, mění hlasitost, přehrává/pozastavuje a přijímá/ukončuje hovory.

---

## Jak to funguje

| Akce s joystickem       | Co se stane v telefonu                          |
| ----------------------- | ----------------------------------------------- |
| Stisknutí tlačítka (SW) | Přehrát / Pozastavit / Přijmout hovor / Zavěsit |
| Joystick doleva         | Předchozí skladba                               |
| Joystick doprava        | Další skladba                                   |
| Joystick nahoru         | Zvýšit hlasitost                                |
| Joystick dolů           | Snížit hlasitost                                |

---

## Co budete potřebovat

### Součástky

- Vývojová deska **ESP32-C3 DevKitM-1** (nebo kompatibilní ESP32-C3)
- Analogový joystick s tlačítkem (modul s piny VRX, VRY, SW, VCC, GND)
- USB-C kabel pro programování desky

### Zapojení

| Joystick | ESP32-C3 |
| -------- | -------- |
| VCC      | 3.3V     |
| GND      | GND      |
| VRX      | GPIO 4   |
| VRY      | GPIO 3   |
| SW       | GPIO 2   |

---

## Instalace krok za krokem

### 1. Nainstalujte VS Code

Stáhněte a nainstalujte **Visual Studio Code** (zdarma):  
https://code.visualstudio.com/

---

### 2. Nainstalujte rozšíření PlatformIO

PlatformIO je rozšíření pro VS Code, které umožňuje programovat mikrokontroléry jako ESP32.

1. Otevřete VS Code
2. V levém panelu klikněte na ikonu **Extensions** (čtvereček s kouskem)  
   nebo stiskněte `Ctrl+Shift+X` (na Mac: `Cmd+Shift+X`)
3. Do vyhledávacího pole napište: `PlatformIO IDE`
4. Klikněte na **Install** u výsledku od autorů PlatformIO

> Po instalaci se VS Code restartuje. V levém panelu se objeví ikona PlatformIO (mraveneček 🐜).

---

### 3. Otevřete projekt

1. Klikněte na ikonu PlatformIO v levém panelu
2. Vyberte **Open** → **Open Project**
3. Přejděte do složky s tímto projektem a klikněte **Open "joystick_phone_remote"**

---

### 4. Připojte desku ESP32-C3

Připojte desku USB-C kabelem k počítači. Systém ji automaticky rozpozná jako sériový port.

> **Pozor pro macOS:** Pokud systém desku nerozpozná, možná budete potřebovat driver CH340/CH341. Stáhněte ho zde: https://www.wch-ic.com/downloads/CH341SER_MAC_ZIP.html

---

### 5. Nahrajte firmware do desky

1. Ve VS Code dole v modrém pruhu klikněte na šipku **→ Upload** (nebo stiskněte `Ctrl+Alt+U`)
2. PlatformIO automaticky stáhne všechny potřebné knihovny (včetně ESP32-BLE-Keyboard) a nahraje kód do desky
3. Po dokončení se v terminálu zobrazí `SUCCESS`

> První nahrání může trvat několik minut — PlatformIO stahuje platformu ESP32.

---

### 6. Spárujte s telefonem přes Bluetooth

1. Na desce se po spuštění automaticky aktivuje Bluetooth
2. Na telefonu otevřete **Nastavení → Bluetooth**
3. Ve výsledcích vyhledávání se zobrazí zařízení s názvem **PhoneMediaJoystick**
4. Klepněte na něj a potvrďte spárování
5. Hotovo — joystick teď ovládá přehrávač hudby

---

## Sledování výstupu (volitelné)

Pokud chcete vidět, co deska dělá v reálném čase (pro diagnostiku):

1. Dole v modrém pruhu VS Code klikněte na ikonu zástrčky **Serial Monitor**
2. Rychlost přenosu je nastavena na **115200 baud**
3. V monitoru uvidíte zprávy jako `MEDIA -> DALŠÍ SKLADBA` při pohybu joystickem nebo `TLAČÍTKO -> PŘEHRÁT/POZASTAVIT / PŘIJMOUT-ZAVĚSIT HOVOR` při stisku tlačítka

---

## Časté problémy

**Deska se neobjeví v seznamu portů**  
→ Zkuste jiný USB kabel (některé kabely jsou pouze nabíjecí, bez datového přenosu)

**Bluetooth se nepřipojí**  
→ Zkuste smazat staré spárování v telefonu a spárovat znovu

**Kompilace selže s chybou knihovny**  
→ Zkontrolujte připojení k internetu — PlatformIO potřebuje stáhnout knihovnu ESP32-BLE-Keyboard z GitHubu

**Joystick nereaguje správně**  
→ Zkontrolujte zapojení pinů (VRX na GPIO4, VRY na GPIO3, SW na GPIO2)
