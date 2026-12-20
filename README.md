<div align="center">

# 🤖 Robot Arduino 4.0 — Robot tagliaerba open source

**Progettato, costruito e programmato da Marco Bedendo**  
*Un robot tagliaerba autonomo nato dalla stampa 3D e sviluppato fino a un’elettronica dedicata, modulare ed espandibile.*

![Arduino Mega](https://img.shields.io/badge/Arduino-Mega_2560-00878F?logo=arduino&logoColor=white)
![Arduino Nano](https://img.shields.io/badge/Arduino-Nano-00878F?logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-Wi--Fi_%7C_MQTT_%7C_OTA-E7352C?logo=espressif&logoColor=white)
![Home Assistant](https://img.shields.io/badge/Home_Assistant-Integrato-41BDF5?logo=homeassistant&logoColor=white)
![PCB](https://img.shields.io/badge/PCB-V2.0-38761D)

![Robot Arduino 4.0 reale e funzionante nel giardino](Img/Robot_Reale/01_robot_in_giardino.webp)

**[▶ Guarda il Robot Arduino 4.0 realmente in funzione — playlist video YouTube](https://www.youtube.com/playlist?list=PLRc4bmsU-LozTj3mKW7rXwxgHNn5frd5H)**

**[Modello 3D del robot su MakerWorld](https://makerworld.com/it/models/420276-arduino-robot-lawnmower-robot-tagliaerba-arduino#profileId-323001)** · **[Base di ricarica](https://makerworld.com/it/models/432910-arduino-robotic-lawnmower-charging-base#profileId-337517)** · **[Video dimostrativi su YouTube](https://www.youtube.com/playlist?list=PLRc4bmsU-LozTj3mKW7rXwxgHNn5frd5H)** · **[Card Home Assistant](https://github.com/Marcobedendo78/Robot-joystick-card)**

</div>

> **Novità V2.0 — dicembre 2026:** scheda madre progettata su misura, tre microcontrollori con compiti separati, ESP32 con configurazione Wi-Fi/MQTT e OTA, nuova gestione delle alimentazioni, controllo della lama, telemetria, Home Assistant e nuove predisposizioni per espansioni future.

## 📖 Indice

- [Il progetto](#-il-progetto)
- [Dal progetto Fusion 360 al robot costruito](#-dal-progetto-fusion-360-al-robot-costruito)
- [Video del robot in funzione](#-video-del-robot-in-funzione)
- [Architettura elettronica](#-architettura-elettronica)
- [Tre PCB progettati su misura](#-tre-pcb-progettati-su-misura)
- [Distinta materiali e costi indicativi](#-distinta-materiali-e-costi-indicativi)
- [Firmware: Mega, Nano ed ESP32](#-firmware-mega-nano-ed-esp32)
- [Navigazione, sensori e sicurezza](#-navigazione-sensori-e-sicurezza)
- [Posa del filo perimetrale e base di ricarica](#-posa-del-filo-perimetrale-e-base-di-ricarica)
- [Home Assistant e notifiche](#-home-assistant-e-notifiche)
- [Schemi di collegamento V2.0](#-schemi-di-collegamento-v20)
- [Galleria: PCB e test a banco](#-galleria-pcb-e-test-a-banco)
- [Montaggio, alimentazione e avvertenze](#-montaggio-alimentazione-e-avvertenze)
- [Roadmap e disponibilità dei PCB](#-roadmap-e-disponibilità-dei-pcb)

## 🌱 Il progetto

**Robot Arduino 4.0** è un progetto personale di robot tagliaerba autonomo, sviluppato dalla progettazione meccanica 3D fino alla costruzione della macchina, alla progettazione delle schede elettroniche e all’integrazione software. Non è un kit commerciale: è una piattaforma DIY in continua evoluzione, con codice condiviso e una documentazione che permette di seguirne lo sviluppo.

La macchina impiega uno **chassis snodato**, componenti stampati prevalentemente in **ASA/ABS**, battistrada sostituibili in **TPU** e parti meccaniche rinforzate o metalliche nei punti maggiormente sollecitati. Il taglio, il rientro autonomo alla base e l’interazione con i sensori sono gestiti dal firmware; il controllo remoto e la telemetria passano attraverso **ESP32 → MQTT → Home Assistant**.

Le parti stampabili del robot e della base di ricarica sono pubblicate separatamente su [MakerWorld](https://makerworld.com/it/models/420276-arduino-robot-lawnmower-robot-tagliaerba-arduino#profileId-323001).

## 📐 Dal progetto Fusion 360 al robot costruito

**Robot Arduino 4.0 non è soltanto uno schema elettronico o un modello 3D:** il progetto nasce in **Autodesk Fusion 360**, viene realizzato fisicamente con stampa 3D, lavorazioni meccaniche e assemblaggio, e viene poi provato sul prato. Le immagini seguenti documentano il percorso dal CAD al robot vero, compresa la progettazione della sua **base di ricarica**.

### Il robot progettato in Autodesk Fusion 360

Il modello 3D comprende **scocca, telaio snodato, due grandi ruote motrici, ruote anteriori orientabili, supporti, trasmissioni, gruppo di taglio e struttura per il docking**. Le viste in sezione consentono anche di osservare gli ingombri e il posizionamento dei componenti.

| Vista anteriore e meccanica del robot | Vista posteriore e alloggiamento elettronica |
| :---: | :---: |
| ![Modello 3D del robot Arduino 4.0 progettato in Fusion 360](Img/Progettazione_Fusion360/Robot/01_robot_vista_anteriore_3D.webp) | ![Vista posteriore del robot nel progetto Fusion 360](Img/Progettazione_Fusion360/Robot/04_robot_vista_posteriore_3D.webp) |
| **Robot e stazione di ricarica, modello d'assieme** | **Sezione longitudinale del robot in posizione di ricarica** |
| ![Assieme robot e base di ricarica](Img/Progettazione_Fusion360/Robot/05_robot_e_stazione_ricarica.webp) | ![Sezione CAD per verificare il corretto accoppiamento robot e base](Img/Progettazione_Fusion360/Robot/09_sezione_longitudinale_assieme.webp) |

<details>
<summary><b>Altre 6 immagini CAD del robot: viste e sezioni tecniche</b></summary>

**Vista frontale**

![Progetto Fusion 360 — vista frontale](Img/Progettazione_Fusion360/Robot/02_robot_vista_frontale.webp)

**Prospettiva anteriore**

![Progetto Fusion 360 — prospettiva anteriore](Img/Progettazione_Fusion360/Robot/03_robot_frontale_prospettiva.webp)

**Posizionamento sulla stazione di ricarica**

![Assieme robot e base, vista prospettica](Img/Progettazione_Fusion360/Robot/06_robot_sulla_base_ricarica.webp)

**Sezione frontale dell'unità di ricarica**

![Sezione frontale robot-base](Img/Progettazione_Fusion360/Robot/07_sezione_frontale_stazione.webp)

**Profilo del robot durante il docking**

![Vista laterale del progetto robot con docking](Img/Progettazione_Fusion360/Robot/08_vista_laterale_docking.webp)

**Dettaglio dell'interfaccia robot–stazione**

![Dettaglio 3D dell'interfaccia di ricarica](Img/Progettazione_Fusion360/Robot/10_dettaglio_stazione_di_ricarica.webp)

</details>

### Base di ricarica: progettazione e componenti interni

La **base di ricarica** è un progetto meccanico dedicato, con **struttura, guida di ingresso, contatti elettrici e vano per l'alimentazione**. Le viste sezionate mostrano come sono collocati i componenti e come il robot si avvicina al punto di ricarica. I file stampabili sono disponibili su **[MakerWorld — Charging Base](https://makerworld.com/it/models/432910-arduino-robotic-lawnmower-charging-base#profileId-337517)**.

| Base di ricarica in Fusion 360 | Sezione della struttura e vano interno |
| :---: | :---: |
| ![Vista CAD della base di ricarica personalizzata](Img/Progettazione_Fusion360/Base_Ricarica/01_base_ricarica_completa.webp) | ![Modello sezionato della base di ricarica](Img/Progettazione_Fusion360/Base_Ricarica/02_base_ricarica_sezionata_3D.webp) |

<details>
<summary><b>Altre 4 immagini CAD della base di ricarica e dei suoi componenti</b></summary>

![Sezione frontale della base di ricarica](Img/Progettazione_Fusion360/Base_Ricarica/03_base_ricarica_sezione_frontale.webp)

![Vista del vano alimentatore ed elettronica](Img/Progettazione_Fusion360/Base_Ricarica/04_base_ricarica_elettronica.webp)

![Sezione tecnica del vano di ricarica](Img/Progettazione_Fusion360/Base_Ricarica/05_base_ricarica_sezione_tecnica.webp)

![Sezione prospettica della base di ricarica](Img/Progettazione_Fusion360/Base_Ricarica/06_base_ricarica_sezione_3D.webp)

</details>

### Dalla progettazione alla costruzione reale

Queste **fotografie del robot reale** mostrano il prototipo assemblato, i particolari del disco di taglio, il cablaggio dei componenti elettronici e la disposizione di motori e driver. Le foto della struttura interna documentano il lavoro di montaggio e manutenzione.

| Robot costruito, pronto per la prova sul prato | Disco di taglio visto dal basso |
| :---: | :---: |
| ![Robot Arduino 4.0 fotografato sul prato](Img/Robot_Reale/01_robot_in_giardino.webp) | ![Dettaglio della sottoscocca e del disco porta-lame](Img/Robot_Reale/02_disco_taglio_sottoscocca.webp) |
| **Vano elettronico e cablaggi** | **Motori ruote e driver di potenza** |
| ![Vano interno del robot con elettronica e cablaggi](Img/Robot_Reale/03_vano_elettronica_e_cablaggi.webp) | ![Motori delle ruote e driver di trazione del robot](Img/Robot_Reale/04_motori_e_driver_trazione.webp) |

Le immagini raccontano **diverse fasi e revisioni** del progetto: alcuni dettagli meccanici o cablaggi delle fotografie storiche potrebbero essere diversi dalla più recente scheda madre **V2.0**.

## 🎥 Video del robot in funzione

Le fotografie e i render sono utili per conoscere la costruzione, ma per vedere **come lavora realmente il robot** è disponibile una **playlist YouTube dedicata al progetto**. I video documentano la macchina fisica, non una semplice simulazione in Fusion 360.

<div align="center">

[![YouTube — Guarda la playlist del Robot Arduino 4.0](https://img.shields.io/badge/YouTube-GUARDA_IL_ROBOT_IN_AZIONE-FF0000?logo=youtube&logoColor=white&style=for-the-badge)](https://www.youtube.com/playlist?list=PLRc4bmsU-LozTj3mKW7rXwxgHNn5frd5H)

**[▶ Apri la playlist completa dei video del robot tagliaerba Arduino 4.0](https://www.youtube.com/playlist?list=PLRc4bmsU-LozTj3mKW7rXwxgHNn5frd5H)**

</div>

La playlist è il riferimento visivo per chi desidera valutare il funzionamento del prototipo prima di riprodurre le parti stampate, studiare il firmware o richiedere informazioni sui PCB.

## 🧠 Architettura elettronica

| Unità | Firmware | Ruolo principale |
| --- | --- | --- |
| **Arduino Mega 2560** | [`MEGA_V2_0_6/`](MEGA_V2_0_6/) | Logica di falciatura, navigazione, manovre, tracciatura del filo, gestione dei motori, controlli di sicurezza, menu e timer. |
| **Arduino Nano** | [`Nano_V3/`](Nano_V3/) | Acquisizione dei segnali analogici: batteria, correnti, pioggia; comunicazione seriale con Mega. |
| **ESP32-WROOM-32** | [`ESP32_PlatformIO/`](ESP32_PlatformIO/) | Wi-Fi, MQTT, autodiscovery per Home Assistant, ricezione comandi, joystick, sincronizzazione dei timer e aggiornamenti OTA. |
| **Arduino Uno (base filo)** | [`Trasmettitore_filo_perimetrale/`](Trasmettitore_filo_perimetrale/) | Generazione del segnale trasmesso sul filo perimetrale; circuito separato dal controllo del robot. |

Il controllo in tempo reale rimane sul Mega: **la connessione Wi-Fi non è indispensabile per tutte le operazioni locali**. ESP32 e Nano comunicano con la logica principale attraverso interfacce seriali dedicate. Le revisioni precedenti del progetto rimangono nel repository come archivio storico.

## 🔌 Tre PCB progettati su misura

### 1 · Scheda madre Robot Arduino 4.0 V2.0

![Scheda madre e moduli assemblati](Img/PCB_V2_0/04_pcb_frontale_moduli.webp)

La **scheda madre V2.0** sostituisce gran parte dei collegamenti volanti con un unico centro di distribuzione dell’alimentazione e dei segnali:

- sedi dedicate per **Arduino Mega, Arduino Nano ed ESP32**;
- connettori identificati per **motori, sonar, filo perimetrale, display, pulsanti, RTC e sensori**;
- regolazione/distribuzione delle alimentazioni logiche **5 V** e della linea **12 V** per le luci;
- protezioni e filtraggio delle alimentazioni, con **raffreddamento attivo** delle sezioni elettroniche;
- **RTC DS3231**, bus **I²C 5 V** e predisposizione I²C **3,3 V**;
- interfacce e spazi previsti per **SIM7600 (rete cellulare/GNSS)**, **Raspberry Pi** ed ulteriori periferiche;
- collegamenti di potenza su connettori dedicati e organizzazione più ordinata dei cablaggi.

**Nota sulle espansioni:** la predisposizione del PCB per SIM7600, GPS e Raspberry Pi **non significa** che navigazione GPS/RTK, visione artificiale o passaggio automatico da Wi-Fi a 4G siano già implementati nel firmware pubblicato. Sono possibilità di sviluppo future.

### 2 · PCB di protezione del driver lama e alimentazione ausiliaria

La scheda aggiuntiva comprende una sezione destinata alla **gestione dei transitori elettrici della frenatura del motore lama** (compreso un condensatore da **3300 µF / 63 V**) e una sezione di conversione di alimentazione per un **futuro Raspberry Pi**. Il suo impiego va verificato rispetto al driver e al motore installati: non sostituisce fusibili, BMS o le altre protezioni elettriche.

### 3 · PCB di distribuzione 5 V

La piccola scheda di distribuzione riunisce i connettori di alimentazione a **5 V** destinati ai sensori. È particolarmente utile sullo **chassis snodato**, perché evita di far attraversare il punto di articolazione a troppi cavi separati e semplifica manutenzione, montaggio e sostituzione dei sensori.

![Le tre schede del sistema V2.0](Img/PCB_V2_0/06_tre_pcb_assemblati.webp)

## 🧾 Distinta materiali e costi indicativi

Questa è la **lista di acquisto dei componenti indicati per il progetto**, divisa fra **stazione di ricarica** e **robot tagliaerba**. È utile a chi vuole riprodurre le parti elettroniche senza confondere le esigenze della base con quelle del robot.

> **Prezzi indicativi — dicembre 2026.** Le cifre in euro sono **stime di budget per singolo pezzo**, non prezzi di carrello o offerte AliExpress verificate in tempo reale per ogni riga. Cambiano in base al venditore, alla qualità, alla quantità minima e al paese di spedizione. **IVA, spedizione, dazi e sconti possono modificare il totale.** I collegamenti «Ricerca AliExpress» aprono una **ricerca per modello**, non un annuncio controllato/garantito; selezionare solo componenti con le caratteristiche elencate.

### Stazione di ricarica — componenti elettronici

| Componente | Q.tà | Prezzo unit. stimato | Totale stimato | Link / note |
| --- | ---: | ---: | ---: | --- |
| Arduino Uno R3 | 1 | € 9,00 | € 9,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-Arduino-Uno-R3.html) · Scheda di controllo del trasmettitore/base |
| Step-down LM2596 | 2 | € 2,50 | € 5,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-LM2596-step-down.html) · Alimentazione Arduino Uno e ventola 24 V, da regolare |
| Step-down 9 A / 300 W (XL4016 o equivalente CC/CV) | 1 | € 7,00 | € 7,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-300W-9A-XL4016-CC-CV.html) · Regolazione corrente/tensione di ricarica: verificare la curva CC/CV |
| Ventola 40 × 40 × 10 mm, 24 V | 1 | € 4,00 | € 4,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-40x40x10-24V-fan.html) · Raffreddamento del vano base |
| Alimentatore Mean Well **LRS-150-36** (36 V / 4,3 A) | 1 | € 24,00 | € 24,00 | [RS Components — LRS-150-36](https://it.rs-online.com/web/p/alimentatori-switching/0424820) |
| Driver BTS7960 / IBT-2 | 1 | € 8,00 | € 8,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-BTS7960-IBT-2.html) · Driver previsto nella stazione |

**Totale indicativo della sola lista base: € 57,00.**

Il **Mean Well LRS-150-36** è un alimentatore **36 V / 4,3 A** (non un caricabatterie LiPo CC/CV autonomo). La sezione di regolazione e limitazione della carica, BMS, protezioni e cablaggio devono essere verificati in base alla batteria effettivamente installata. L'alimentatore lavora con **tensione di rete**: usare un contenitore adeguato, terra di protezione, fusibili e precauzioni appropriate.

### Robot tagliaerba — componenti principali

| Componente | Q.tà | Prezzo unit. stimato | Totale stimato | Link / note |
| --- | ---: | ---: | ---: | --- |
| Arduino Mega 2560 R3 | 1 | € 18,00 | € 18,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-arduino-mega-2560-r3.html) · Controllo principale |
| Arduino Nano | 1 | € 5,00 | € 5,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-arduino-nano-atmega328p.html) · Acquisizione sensori |
| ESP32 DevKit / WROOM-32 **38 pin (2 × 19)** | 1 | € 7,00 | € 7,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-esp32-wroom-32-devkit-38-pin.html) · Verificare ingombri, USB e pinout |
| Driver BTS7960 / IBT-2 | 2 | € 8,00 | € 16,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-BTS7960-IBT-2.html) · Ruote DX / SX |
| Step-down 9 A / 300 W (XL4016 o equivalente) | 2 | € 7,00 | € 14,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-300W-9A-XL4016.html) · Controllare le specifiche e il raffreddamento |
| Driver BLDC **ZS-X11D1** 16 A / 450 W | 1 | € 16,00 | € 16,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-ZS-X11D1-450W-BLDC-driver.html) · Driver del motore brushless JK57BLS03; nel firmware questa modalità si chiama `USE_DRIVER_ZS_X11H` |
| Ultrasuoni impermeabili **JSN-SR04T V3.0**, sonda integrata | 2 | € 7,00 | € 14,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-JSN-SR04T-V3-waterproof-ultrasonic.html) · Quantità fornita: 2; firmware Mega prevede 3 ingressi sonar |
| Amplificatore audio **LM386** 200× | 2 | € 2,00 | € 4,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-LM386-200x-audio-amplifier-module.html) · Ricevitori del filo |
| Induttanza indicata **150 mH** (valore da verificare: marcatura 151 = tipicamente 150 µH) | 2 | € 1,00 | € 2,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-150uH-151-inductor.html) · **Non acquistare senza controllare il valore reale** |
| Sensore reed magnetico **NO** (normalmente aperto) | 2 | € 2,00 | € 4,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-magnetic-reed-switch-normally-open.html) · Finecorsa / rilevamento |
| Motore BLDC **JK57BLS03**, 57 mm, 36 V | 1 | € 75,00 | € 75,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-JK57BLS03-36V-brushless-motor.html) · Il costruttore indica **138 W**, non 180 W: verificare la sigla |
| Motoriduttore Micromotors **E192.24.180** (24 V, 180:1) | 2 | € 49,00 | € 98,00 | [C.S. Elettronica — E192.24.180](https://www.cselettronica.net/elettronica/motori/motori-con-riduttore/serie-e192/e192-motoriduttore-24vdc-22-20-giri-minuto.1.1.1487.gp.21449.uw) |
| Pulsante momentaneo impermeabile **Gebildet 16 mm**, SPST, testa piatta | 4 | € 3,00 | € 12,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-Gebildet-16mm-SPST-waterproof-push-button.html) · Pulsanti pannello |
| Interruttore a bilanciere impermeabile **Gebildet 12/24 V 20 A** con LED | 1 | € 5,00 | € 5,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-Gebildet-waterproof-rocker-switch-20A-LED.html) · Verificare portata in DC, dimensioni e collegamenti LED |
| LCD **HD44780 16×2** con adattatore I²C | 1 | € 6,00 | € 6,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-1602-HD44780-LCD-I2C-module.html) · Display menu |
| Sensore pioggia / livello acqua 3–5 V, **scheda rossa** | 1 | € 3,00 | € 3,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-red-water-level-rain-sensor-arduino-3V-5V.html) · Modello rosso richiesto |
| Molla di compressione **Ø20 mm**, filo **Ø1,2 mm**, lunghezza libera **30 mm** | 1 | € 4,00 | € 4,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-compression-spring-20mm-1.2mm-30mm.html) · Controllare diametro interno/esterno e corsa |
| Connettore impermeabile **CNLINKO YU-USB 3.0 IP67** | 1 | € 16,00 | € 16,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-CNLINKO-YU-USB3-IP67.html) · Controllare la variante presa/pannello e l'accoppiamento |

### Pacco batteria del robot — LiPo 8S (2 × 4S in serie)

| Componente | Q.tà | Prezzo unit. stimato | Totale stimato | Link / note |
| --- | ---: | ---: | ---: | --- |
| Batteria **DXF LiPo 4S 14,8 V 6200 mAh 80C**, hardcase | 2 | € 60,00 | € 120,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-DXF-14.8V-6200mAh-80C-4S-LiPo-battery.html) · [Scheda DXF](https://dxfpower.com/products/dxf-4s-14-8v-6200mah-80c-hardcase-lipo-battery-with-10awg-ec5-for-1-8-1-10-rc-cars-trucks-buggies-1-6-pack-available) · Verificare connettore EC5/XT90 e dimensioni. |
| **DALY Smart Active Balance BMS 40 A, 4S–8S**, compatibile **8S Li-ion/LiPo**, con bilanciamento attivo integrato | 1 | € 40,00 | € 40,00 | [Ricerca AliExpress](https://www.aliexpress.com/w/wholesale-DALY-Smart-Active-Balance-BMS-40A-4S-8S.html) · [Scheda DALY](https://bmsdaly.com/products/daly100balance-smart-active-balance-bms-250a-300-500a-150a-200-4s-8s-8s-17-8-24s-bt40a-60a80a100a12v24v48v-lcd-jk-li-ion-lifepo4) · Scegliere la variante corretta **4S–8S / 40 A** per celle al litio da 3,7 V nominali. |

**Totale indicativo componenti del pacco batteria: € 160,00.**

I due pacchi **4S da 14,8 V e 6200 mAh** sono collegati **in serie** per ottenere un unico pacco **8S**:

- **Tensione nominale:** **29,6 V** (8 × 3,7 V).
- **Tensione a piena carica:** **33,6 V** (8 × 4,2 V).
- **Capacità risultante:** **6200 mAh (6,2 Ah)**; il collegamento in serie **non raddoppia** la capacità in Ah.
- **Energia nominale teorica:** circa **183,5 Wh**.
- Il **DALY 40 A con bilanciamento attivo integrato** svolge la funzione di BMS e bilanciatore: non è necessario aggiungere un secondo bilanciatore se il modello acquistato integra davvero entrambe le funzioni.

**Attenzione al montaggio:** acquistare due batterie compatibili, possibilmente identiche per modello, età e stato d'uso; verificare le tensioni prima di assemblare il pacco e rispettare le istruzioni DALY per il cablaggio di misura delle **otto celle**. Selezionare espressamente la chimica **Li-ion/LiPo (4,2 V/cella)**, **non LiFePO4**, e verificare che **40 A continui**, spunti dei motori, corrente di ricarica, fusibili, cavi e connettori siano adeguati. L'assemblaggio di un pacco 8S e la ricarica comportano rischi di cortocircuito e incendio; affidarsi a personale competente in caso di dubbi.

**Riepilogo dei costi della distinta (stime, non offerte AliExpress verificate):**

| Sezione | Totale indicativo |
| --- | ---: |
| Elettronica della base di ricarica | **€ 57,00** |
| Elettronica del robot, escluso pacco batteria | **€ 319,00** |
| Pacco batteria 8S (due DXF 4S + DALY BMS) | **€ 160,00** |
| **Totale delle voci elencate** | **€ 536,00** |

Il totale **non è il costo complessivo del robot**: mancano altri componenti indicati sotto, parti meccaniche e costi di produzione.



### Materiale non compreso nei totali

La distinta precedente comprende già **il motore della lama BLDC JK57BLS03 (57 mm, 36 V)**, oltre ai due motori di trazione e ai componenti del pacco batteria 8S. **Il motore lama non deve quindi essere acquistato una seconda volta.**

Per completare il robot, in base alla configurazione scelta, restano da considerare: **PCB V2.0 e schede ausiliarie**, cablaggi e connettori per il pacco 8S, cavi di potenza e segnale, fusibili e dispositivi di arresto/sicurezza, **disco porta-lame e lame con relative protezioni**, componenti meccanici e stampati in 3D, ruote, **filo perimetrale**, trasmettitore e contatti della base di ricarica. Tra le periferiche e i componenti ancora da valutare figurano inoltre **RTC DS3231**, **RPLIDAR A1**, moduli di misura della corrente, eventuali ventole e altri accessori non già compresi nella distinta.

**Bussola QMC5883 e sensore MPU6050:** **non devono essere acquistati separatamente se si sceglie la scheda madre V2.0 già assemblata fornita da me**, perché sono compresi nella fornitura del PCB e li saldo direttamente sulla scheda.

I **536 €** indicati sopra comprendono **solo i materiali già elencati con un prezzo**: non includono il costo dei PCB assemblati e degli altri elementi mancanti. Il costo dei sensori QMC5883 e MPU6050 è pertanto compreso nell'eventuale fornitura della scheda madre assemblata, **non** nel totale di 536 €.

### Verifiche di compatibilità prima di ordinare

1. **Motore lama — identificazione esatta.** Per il **JK57BLS03** il produttore dichiara **36 V, 138 W, 4000 giri/min e 5,3 A**, mentre la descrizione iniziale riportava **180 W**. Controllare l'etichetta del motore e il modello effettivamente montato: [scheda JKongmotor JK57BLS03](https://www.jkongmotor.com/nema-23-jk57bls03-brushless-bldc-dc-motor.html).
2. **Motore e driver lama — due configurazioni alternative.** Nella configurazione attuale, il **motore brushless BLDC JK57BLS03 (36 V)** è comandato dal **driver ZS-X11D1**. Nel firmware Mega questa configurazione è selezionata tramite `USE_DRIVER_ZS_X11H = 1`: **ZS-X11H è la denominazione rimasta nel codice per la modalità brushless**, mentre il driver effettivamente utilizzato nel progetto è **ZS-X11D1**. Ho mantenuto anche la compatibilità con il **precedente motore a spazzole da 12 V / 30 W**, comandato con un **driver BTS7960**, selezionando `USE_DRIVER_BTS7960 = 1` e disabilitando l'altra opzione. **I due driver non sono intercambiabili per lo stesso motore**: scegliere la modalità corretta e seguire lo schema dei collegamenti corrispondente.
3. **Induttori — unità di misura.** L'indicazione ricevuta è **150 mH**, ma su molte induttanze la scritta **«151» indica 150 µH (= 0,15 mH)**, cioè **mille volte meno**. Misurare o leggere il datasheet del componente usato nei ricevitori, prima di ordinarlo. Il link di ricerca suggerisce **150 µH**, da confermare.
4. **Numero di sonar.** La lista richiesta comprende **2 × JSN-SR04T V3.0**. Il firmware `MEGA_V2_0_6` definisce però **tre ingressi sonar (centrale, SX e DX)**: verificare se nella propria configurazione serva un **terzo sensore**.
5. **Driver e step-down.** Non considerare **9 A / 300 W** o **16 A / 450 W** come potenze continue garantite in ogni condizione; valutare raffreddamento, corrente effettiva, dissipazione, tensione massima e protezioni.
6. **Componenti di marca e dimensioni.** Per **Micromotors**, **Mean Well** e **CNLINKO**, preferire il **codice esatto** e un venditore affidabile; per pulsanti, interruttore e molla controllare le **misure meccaniche** prima dell'acquisto.

Per il montaggio seguire gli **[schemi di collegamento V2.0](docs/Collegamenti_V2_0.md)** e verificare sempre il firmware effettivamente caricato. Questa distinta non sostituisce una verifica elettrica completa.

## 💾 Firmware: Mega, Nano ed ESP32

**Questi sono i sorgenti corrispondenti alle versioni fornite per l’aggiornamento V2.0** (le vecchie versioni restano consultabili nel repository).

### Arduino Mega — `MEGA_V2_0_6`

Aprire [`MEGA_V2_0_6/MEGA_V2_0_6.ino`](MEGA_V2_0_6/MEGA_V2_0_6.ino) nell'**Arduino IDE**, mantenendo **tutti** i file `.ino` nella stessa cartella, e selezionare la scheda **Arduino Mega 2560**. Le librerie utilizzate sono reperibili anche negli archivi storici [`Librerie_Robot_Arduino.zip`](Librerie_Robot_Arduino.zip) e [`Librerie_Robot_Arduino_Agg.zip`](Librerie_Robot_Arduino_Agg.zip); verificare le versioni richieste dagli `#include` nel codice.

La revisione include, tra le altre funzioni, **logiche di sicurezza con MPU6050**, gestione della **corrente lama**, **buzzer**, miglioramenti per la lettura del filo perimetrale, manovre, tracciatura e comunicazione con ESP32. Il firmware mantiene **due configurazioni alternative per il motore lama**: `USE_DRIVER_ZS_X11H` per il **BLDC JK57BLS03 con driver ZS-X11D1** (nome storico della macro nel codice) oppure `USE_DRIVER_BTS7960` per il **vecchio motore a spazzole da 12 V / 30 W con driver BTS7960**. **Attivare una sola opzione, quella corrispondente al motore e al driver realmente installati.**

### Arduino Nano — `Nano_V3`

Aprire [`Nano_V3/Nano_V3.ino`](Nano_V3/Nano_V3.ino) nell'**Arduino IDE** e selezionare l'Arduino Nano corrispondente. Il firmware acquisisce i valori analogici di **corrente carica, tensione batteria, sensore pioggia, corrente ruote e corrente lama**, poi li trasmette al Mega in seriale (`SoftwareSerial`). Il circuito di misura della tensione utilizza il **partitore indicato nel codice** e richiede calibrazione in funzione dell'hardware reale.

### ESP32 — PlatformIO, Wi-Fi/MQTT e OTA

Aprire la cartella [`ESP32_PlatformIO/`](ESP32_PlatformIO/) con **Visual Studio Code + PlatformIO**; il progetto utilizza `esp32dev`, framework Arduino, `PubSubClient` e `ArduinoJson` (vedi [`platformio.ini`](ESP32_PlatformIO/platformio.ini)).

Il **primo caricamento** avviene **via USB**; dopo l'installazione e la configurazione della rete il dispositivo può essere **aggiornato OTA** tramite le funzioni previste dal firmware e dall'integrazione Home Assistant. La configurazione iniziale di Wi-Fi e MQTT è descritta nella [release ESP32 Firmware OTA v2.6](https://github.com/Marcobedendo78/Robot-Arduino-4.0/releases/tag/esp32-v2.6): tramite l'AP **Robot-Setup** e la pagina **192.168.4.1** si inseriscono SSID/password Wi-Fi e indirizzo/utente/password MQTT, senza dover modificare il sorgente. Verificare sempre i parametri della rete locale prima dell'uso. **Cambiare la password predefinita dell'AP di configurazione** presente in `src/main.cpp` prima di distribuire la propria installazione.

> **Non caricare la directory `.pio/` su GitHub:** contiene artefatti di build, binari temporanei e dipendenze compilate. Qui sono forniti solo i sorgenti e la configurazione PlatformIO necessari a ricompilare il firmware.

## 🧭 Navigazione, sensori e sicurezza

La piattaforma combina diversi sistemi di rilevamento, senza dipendere da un unico sensore:

- **Doppio sensore del filo perimetrale** per localizzazione e tracciatura del cavo; ricerca e ritorno alla base, incluse manovre di recupero.
- **RPLIDAR A1**, **tre ultrasuoni**, **paraurti/interruttori** per la rilevazione di ostacoli e i controlli locali.
- **MPU6050** per il riferimento giroscopico e la verifica di inclinazioni/sollevamenti, con arresti di sicurezza previsti dal firmware.
- **Bussola QMC5883**, **RTC DS3231**, sensore pioggia e monitoraggio di batteria/assorbimenti.
- **Timer di lavoro**, menu LCD 16×2 I²C, comandi manuali e gestione degli stati operativi.

I sistemi di navigazione e protezione sono funzionalità software del progetto: **non certificano** il robot come prodotto sicuro per l'impiego non sorvegliato. Ogni modifica hardware/firmware richiede collaudi, soprattutto prima di montare la lama.

## 🧵 Posa del filo perimetrale e base di ricarica

La disposizione del filo perimetrale influenza **precisione della tracciatura, raggiungimento delle zone e affidabilità dell'attracco**. Questo schema illustra una possibile installazione attorno a casa, piscina, alberi e aiuole, con due aree di lavoro (Zona 1 e Zona 2).

![Esempio di posa del filo perimetrale con zone di lavoro, isole e base di ricarica](Img/Collegamenti_V2_0/06_schema_posa_filo_perimetrale.webp)

**[Apri lo schema di posa a dimensione originale](Img/Collegamenti_V2_0/06_schema_posa_filo_perimetrale.webp)**

### Indicazioni pratiche per la posa

- **Tracciare un percorso continuo**, con curve dolci in corrispondenza degli angoli: evitare cambi di direzione troppo bruschi che possono rendere difficoltosa la tracciatura.
- **Rispettare la distanza dagli ostacoli e dai bordi.** Nell'esempio è indicata una distanza di **27–30 cm da un bordo**. È una quota illustrativa: va adattata alle dimensioni del robot, al terreno e alla reale precisione del sistema di rilevamento.
- **Gestire aiuole, alberi e cespugli come zone da escludere**, creando percorsi di filo adeguati attorno agli ostacoli; nello schema è illustrato anche il ritorno ravvicinato dei tratti di filo in prossimità di un'aiuola.
- **Lasciare almeno 1,5 m di filo rettilineo in prossimità della base di ricarica.** Questa indicazione nello schema si riferisce al **tratto di avvicinamento alla base**, non alla larghezza di un passaggio tra le zone. Il tratto rettilineo aiuta il robot ad allinearsi correttamente per l'aggancio ai contatti di ricarica.
- **Separare le due zone con due tratti di filo distanti 8–10 cm.** Nello schema i due tratti paralleli e ravvicinati servono a **delimitare Zona 1 e Zona 2**, in modo che il robot non attraversi liberamente il collegamento tra le aree. Verificare la posa e il comportamento dei sensori sul proprio impianto prima di iniziare la falciatura.

> **Attenzione:** lo schema è un *esempio di installazione*, non una planimetria valida per qualsiasi giardino. Perimetro, ostacoli, distanza dai bordi, attraversamenti e posizione della base vanno adattati e provati sul terreno, senza lama montata durante la prima taratura.

### Un consiglio importante: lasciare un tratto rettilineo davanti alla base

**Consiglio di prevedere almeno 1,5 m di filo rettilineo nella zona di avvicinamento alla stazione di ricarica**, come indicato nello schema. Il robot può così stabilizzare la tracciatura e allinearsi ai contatti prima dell'ingresso in base. È una misura consigliata per facilitare la manovra, da adattare e verificare sul proprio impianto.

Nel mio impianto personale la base si trova **in prossimità di una curva**: il robot riesce a rientrare, ma la manovra è più complicata rispetto a un avvicinamento rettilineo. Il comportamento reale si può osservare nella **[playlist video del robot su YouTube](https://www.youtube.com/playlist?list=PLRc4bmsU-LozTj3mKW7rXwxgHNn5frd5H)**.

### Scelta del senso di uscita e rientro: orario o antiorario

**Non è obbligatorio installare la base in un unico orientamento prefissato.** Il firmware Mega V2.0 permette di selezionare dal display il verso di tracciatura del filo, in modo da scegliere la disposizione della base più comoda per il proprio giardino.

Nel menu **Tracciatura filo perimetrale → Tracciatura Dir**, la configurazione attuale propone **due combinazioni**:

| Selezione sul display | Uscita e tracciatura verso la zona di lavoro | Rientro alla base |
| --- | --- | --- |
| Pulsante **+** | **Orario** (CW) | **Antiorario** (CCW) |
| Pulsante **−** | **Antiorario** (CCW) | **Orario** (CW) |

Premere **START** per salvare la scelta in EEPROM.

**Precisazione sul firmware V2.0:** i due versi sono impostati come **coppie opposte** dal menu, non come due impostazioni completamente indipendenti. La possibilità di cambiare questa combinazione consente di organizzare il percorso in funzione del posizionamento della stazione e del tracciato del filo.

### Regolazione dal display dopo il montaggio

Una volta installata la base, è possibile adattare i movimenti del robot alle caratteristiche del giardino:

- **Movimenti → Uscita Base:** regola il **tempo di retromarcia per uscire dalla stazione**, espresso in millisecondi (`Mower_Reverse_Base`).
- **Movimenti → Velocità Track / Velocità Base:** permette di adattare la velocità di tracciatura e quella impiegata in prossimità della stazione.
- **Tracciatura filo → Tracciatura Zone:** imposta i **cicli di tracciatura** per raggiungere **Zona 1** e **Zona 2**; questi parametri sono contatori di cicli del firmware, **non distanze espresse in metri**.

La regolazione corretta dipende dalla **forma del perimetro, dalle curve, dalla posizione della base e dalla trazione delle ruote**. Eseguire prove progressive di uscita e rientro, specialmente dopo aver modificato il filo o la configurazione.

## 🏠 Home Assistant e notifiche

Il firmware ESP32 pubblica gli stati del robot tramite **MQTT** e riceve i comandi da Home Assistant. Per il controllo grafico esiste una **card dedicata**, pubblicata in un repository indipendente:

### ➜ [Robot Joystick Card per Home Assistant](https://github.com/Marcobedendo78/Robot-joystick-card)

La card comprende, a seconda della configurazione, **joystick manuale**, comandi di avvio/arresto/rientro, visualizzazione di **batteria e correnti**, indicatori di **falciatura, parcheggio, ricarica, docking, tracciatura del filo** e gestione dei timer. Consultare il repository della card per installazione (anche tramite HACS), risorse e identificativi esatti delle entità.

### 🔔 Automazioni di notifica

Il file [`Home_Assistant/notifiche_robot.yaml`](Home_Assistant/notifiche_robot.yaml) è un **pacchetto Home Assistant** con:

- memorizzazione dell’**inizio del ciclo di lavoro**, con conferma dello stato per evitare falsi avvii;
- notifica di **rientro in base con ricarica confermata** (corrente superiore a **0,8 A** per **10 s**) e calcolo del tempo trascorso fuori base;
- avvisi per **parcheggio** e **stato di errore/possibile sollevamento**;
- selezione dello smartphone attraverso l’helper `input_text.robot_cellulare_notifica`.

**Configurazione consigliata:** copiare il file in `config/packages/notifiche_robot.yaml` e abilitare i package nel `configuration.yaml`:

```yaml
homeassistant:
  packages: !include_dir_named packages
```

Sostituire `notify.mobile_app_tuo_dispositivo` con il proprio servizio reale di notifica nell'helper **Cellulare notifiche robot**. Verificare che gli entity ID creati dall'ESP32 corrispondano a quelli usati nel file (ad esempio `sensor.mower_running`, `sensor.mower_charge`, `sensor.robotmowerbatteryamps`). Evitare una seconda definizione `homeassistant:` nel file `configuration.yaml`: se già presente, aggiungere solo la voce `packages:` alla sezione esistente.

## 🔧 Schemi di collegamento V2.0

Le immagini sono riferite alla **nuova scheda madre V2.0**. Sono riportati qui tutti gli schemi condivisi: usare i nomi serigrafati sui connettori e ricontrollare **polarità, tensioni, massa comune e limiti dei driver** prima di alimentare la macchina.

| Schema | Che cosa collega |
| --- | --- |
| [Motori di trazione e driver BTS7960](Img/Collegamenti_V2_0/01_motori_trazione.webp) | Driver ruota destra/sinistra e convertitore di alimentazione. |
| [Motore lama brushless, driver e alimentazioni](Img/Collegamenti_V2_0/02_motore_lama_brushless.webp) | Cablaggi del BLDC, sensori Hall e segnali di comando. |
| [Caricabatterie, batteria e scheda madre](Img/Collegamenti_V2_0/03_ricarica_batteria.webp) | Connessioni per la ricarica della batteria LiPo 8S. |
| [Due sensori del filo perimetrale](Img/Collegamenti_V2_0/04_sensori_filo_perimetrale.webp) | Alimentazione e segnali SX/DX dei ricevitori. |
| [Schema di posa del filo in giardino](Img/Collegamenti_V2_0/06_schema_posa_filo_perimetrale.webp) | Esempio di zone, ostacoli, distanze e disposizione della base. |
| [Display LCD, pulsanti e distribuzione 5 V](Img/Collegamenti_V2_0/05_display_pulsanti_5v.webp) | Interfaccia utente e PCB di alimentazione dei sensori. |

<details>
<summary><b>Apri le cinque immagini dei collegamenti direttamente nel README</b></summary>

### Motori di trazione
![Collegamenti motori di trazione](Img/Collegamenti_V2_0/01_motori_trazione.webp)

### Motore lama brushless
![Collegamenti motore lama brushless](Img/Collegamenti_V2_0/02_motore_lama_brushless.webp)

### Caricabatterie
![Collegamenti per la ricarica](Img/Collegamenti_V2_0/03_ricarica_batteria.webp)

### Sensori filo perimetrale
![Collegamenti sensori del filo perimetrale](Img/Collegamenti_V2_0/04_sensori_filo_perimetrale.webp)

### Display, pulsanti e alimentazione 5 V
![Collegamenti del display e dei pulsanti](Img/Collegamenti_V2_0/05_display_pulsanti_5v.webp)

</details>

## 📸 Galleria: PCB e test a banco

Le foto mostrano **la scheda realmente assemblata**, i moduli installati, il lato inferiore con **Arduino Mega 2560** e l'accensione durante i **test elettronici a banco**. I test su banco documentano alimentazione e montaggio; non sostituiscono le prove dinamiche della macchina completa.

| PCB e installazione | PCB acceso in prova |
| --- | --- |
| ![Vista frontale del PCB montato](Img/PCB_V2_0/01_pcb_frontale_assemblato.webp) | ![PCB acceso nei test a banco](Img/PCB_V2_0/05_pcb_test_banco_acceso.webp) |

<details>
<summary><b>Altre fotografie dei PCB V2.0</b></summary>

![Lato posteriore, Mega installato](Img/PCB_V2_0/02_pcb_posteriore_mega_installato.webp)

![Lato posteriore, dettaglio](Img/PCB_V2_0/03_pcb_posteriore_dettaglio.webp)

![Assemblaggio componenti frontale](Img/PCB_V2_0/04_pcb_frontale_moduli.webp)

![Tre PCB assemblati](Img/PCB_V2_0/06_tre_pcb_assemblati.webp)

</details>

## ⚡ Montaggio, alimentazione e avvertenze

La versione documentata utilizza una **batteria LiPo 8S da 6200 mAh**, con **BMS** e bilanciamento adeguati. Negli schemi di esempio:

| Sezione | Indicazione riportata nello schema | Verifica necessaria |
| --- | --- | --- |
| Motori ruote E192 16 V | Step-down regolato a **16 V / 5 A** | Impostare la tensione in base alla versione reale del motore. |
| Motori ruote E192 24 V | Schema alternativo **26 V** | **Mai superare i limiti del driver BTS7960** (nello schema: **27 V**). |
| Ricarica LiPo 8S | Regolazione indicata **33,2 V / 3,5 A** | Usare una **ricarica CC/CV corretta per LiPo 8S**, verificare BMS e assorbimenti. |

**Sicurezza prima di tutto:** la batteria 8S può erogare correnti elevate e la lama è un organo pericoloso. Installare fusibili/protezioni adeguati, un arresto di emergenza hardware realmente efficace, cablaggi idonei e protezioni meccaniche. Verificare con strumenti polarità e conversioni DC/DC *prima* di collegare i microcontrollori; eseguire le prime prove dei motori **senza disco lama montato**. Gli schemi mostrano un prototipo sperimentale, **non** una certificazione elettrica o di sicurezza.

**Nota sulla compatibilità:** schemi e firmware V2.0 non vanno applicati automaticamente alle PCB precedenti. Le guide storiche ([`README_PCB.md`](README_PCB.md) e [`README_Collegamenti.md`](README_Collegamenti.md)) restano disponibili per documentare le revisioni precedenti.

## 🚀 Roadmap e disponibilità dei PCB

La **V2.0 è una piattaforma predisposta per futuri upgrade** hardware e software, senza dover riprogettare ogni volta tutta l'elettronica: **SIM7600 4G/GNSS**, interfacce di espansione, **Raspberry Pi**, nuove logiche di navigazione e automazioni sono le principali direzioni possibili. Le funzionalità future saranno documentate solo quando effettivamente implementate e testate.

### 🛠️ PCB già assemblati

Le schede progettate per il Robot Arduino 4.0 **possono essere fornite direttamente da me già completamente assemblate e saldate**. Sulla **scheda madre V2.0** fornisco anche **bussola QMC5883 e sensore MPU6050**, saldati e installati da me: non è necessario procurarseli separatamente per questa versione del PCB.

**Su richiesta posso fornire una soluzione ancora più completa**, con:
- **Arduino Mega 2560** già installato e con il firmware **MEGA_V2_0_6** precaricato;
- **Arduino Nano** con firmware **Nano_V3** precaricato;
- **ESP32 a 38 pin** con firmware già installato e predisposto per la configurazione **Wi-Fi/MQTT** e i successivi aggiornamenti **OTA**.

In questa configurazione **non serve programmare inizialmente i tre microcontrollori**: dopo aver collegato correttamente l'hardware, l'utente deve **configurare soltanto la propria rete Wi-Fi e i parametri del broker MQTT sull'ESP32** per la parte di connettività, seguendo le istruzioni della [release ESP32 Firmware OTA v2.6](https://github.com/Marcobedendo78/Robot-Arduino-4.0/releases/tag/esp32-v2.6). In breve: al primo avvio, collegarsi alla rete di configurazione **Robot-Setup**, aprire **192.168.4.1** e inserire SSID e password Wi-Fi, indirizzo IP del broker MQTT, nome utente e password MQTT. **La password della rete temporanea Robot-Setup è riportata nelle istruzioni della release**. Le credenziali vengono salvate dall'ESP32 e mantenute durante gli aggiornamenti OTA.

**Restano comunque necessari** il montaggio del robot e dei relativi dispositivi, i collegamenti elettrici, le regolazioni da display, la verifica delle protezioni e le prove di funzionamento. I PCB forniti non costituiscono un robot completo né una certificazione di sicurezza.

Per informazioni su disponibilità, compatibilità, costi e fornitura, **[contattami tramite il mio profilo GitHub](https://github.com/Marcobedendo78)** oppure **[apri una richiesta (Issue)](https://github.com/Marcobedendo78/Robot-Arduino-4.0/issues)**.

### 🔗 Altri link

- **[Robot completo e file per stampa 3D — MakerWorld](https://makerworld.com/it/models/420276-arduino-robot-lawnmower-robot-tagliaerba-arduino#profileId-323001)**
- **[Base di ricarica stampabile — MakerWorld](https://makerworld.com/it/models/432910-arduino-robotic-lawnmower-charging-base#profileId-337517)**
- **[Home Assistant Robot Joystick Card — GitHub](https://github.com/Marcobedendo78/Robot-joystick-card)**
- **[Video reali del robot funzionante — Playlist YouTube](https://www.youtube.com/playlist?list=PLRc4bmsU-LozTj3mKW7rXwxgHNn5frd5H)**

---

<div align="center">

**Robot Arduino 4.0 — dalla progettazione meccanica all'elettronica, fino al firmware e alla domotica.**  
*Sviluppo sperimentale indipendente • Codice e documentazione condivisi per studio, confronto e miglioramento continuo.*

</div>
