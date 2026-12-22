# Automatski krov na kišu (Arduino Uno)

Projekat iz predmeta **Uvod u robotiku**.
Maketa kuće sa krovom od papirne lepeze. Kada senzor vode oseti vlagu, servo motor **razvija lepezu** (krov se otvara), a kada se senzor osuši, lepeza se **sklapa**. Zujalica i LED signaliziraju da je počela kiša.

Ideja: YouTube Short „Rain Detector Project" (eazytronic), https://www.youtube.com/shorts/m6XN934AXVI

## Tim i podela zadataka

Projekat su **zajedno, u paru** radile:

- **Anja Petrović (82/2025 RN):** izrada makete kuće i krova od papirne lepeze (crtanje, sečenje, lepljenje).
- **Andrea Dučić (81/2025 RN):** prezentacija, Wokwi simulacija i postavljanje projekta na GitHub.
- **Zajednički:** povezivanje Arduina (senzor vode, servo, zujalica i LED na breadboard-u) i pisanje programa.

## Maketa i demonstracija

Kartonska kuća sa krovom od papirne lepeze koju pokreće servo motor. Senzor vode je pored makete.

| Krov zatvoren (suvo) | Krov otvoren (kiša) |
|---|---|
| ![Krov otvoren](krov-otvoren.jpg) | ![Krov zatvoren](krov-zatvoren.jpg) |

Elektronika (Arduino Uno, breadboard, senzor vode, servo):

![Elektronika](elektronika.jpg)

Video demonstracija: [demo.mp4](demo.mp4). Kap vode na senzor otvara krov, a posle brisanja senzora krov se zatvara.

## Komponente

| Komponenta | Količina | Uloga |
|---|---|---|
| Arduino Uno | 1 | Mikrokontroler, čita senzor i upravlja izlazima |
| Senzor vode (S, +, −) | 1 | Detektuje vodu/kišu |
| Servo motor SG90 | 1 | Pokreće lepezu (otvara/zatvara krov) |
| Zujalica | 1 | Zvučni signal kada počne kiša |
| LED dioda (zelena) | 1 | Svetli dok je krov otvoren |
| Otpornik 220 Ω | 1 | Ograničava struju kroz LED |
| Breadboard + žice | | Povezivanje |
| Maketa kuće + papirna lepeza | | Model krova |

## Kako rade korišćene komponente

**Senzor vode.** Na pločici su paralelne bakarne linije koje nisu povezane. Kad ih voda premosti, kroz nju protiče mala struja i napon na izlazu **S** raste. Suv senzor daje 0, a što je više vode, to je očitavanje veće. Arduino ga čita preko analognog ulaza **A0**. Njegov ADC je 10-bitni i vraća vrednosti od 0 do 1023 (0 V do 5 V, oko 4,9 mV po koraku). Napajanje: + na 5 V, − na GND.

**Servo motor SG90.** Sadrži DC motor, reduktor, potenciometar koji meri položaj osovine i kontrolnu elektroniku. Ugao se zadaje širinom impulsa koji se šalje na signalnu žicu (**PWM**, vidi dole). Servo drži zadati ugao dok mu stiže signal. Žice: smeđa GND, crvena 5 V, narandžasta signal (pin D9).

**PWM (Pulse Width Modulation).** Signal je niz impulsa koji se ponavlja svakih 20 ms (50 Hz). Širina impulsa određuje ugao: oko 1 ms je 0°, oko 1,5 ms je 90°, oko 2 ms je 180°. Kod koristi biblioteku `Servo.h`, koja ovaj signal pravi na pinu D9 (na Uno pločici pin sa oznakom ~ podržava PWM). Pošto servo ne treba da skoči odjednom, kod ga pomera u koracima od po 1° sa pauzom od 15 ms.

**Zujalica.** Piezo element koji pišti kad dobije naizmenični signal. Funkcija `tone(8, 1000)` pravi pravougaoni signal od 1000 Hz na pinu D8.

**LED i otpornik 220 Ω.** LED svetli samo u jednom smeru (duža nožica je +). Otpornik ograničava struju kroz diodu, jer bi bez njega LED (i pin) bili oštećeni.

## Šema povezivanja

![Šema povezivanja](sema_povezivanja.png)

| Komponenta | Pin komponente | Arduino |
|---|---|---|
| Senzor vode | S | A0 |
| Senzor vode | + | 5 V |
| Senzor vode | − | GND |
| Servo | signal (narandžasta) | D9 |
| Servo | napajanje (crvena) | 5 V |
| Servo | GND (smeđa) | GND |
| Zujalica | + | D8 |
| Zujalica | − | GND |
| LED | + (duža) preko otpornika 220 Ω | D7 |
| LED | − (kraća) | GND |

Arduino ima samo jedan pin 5 V, pa se 5 V i GND razvode preko šina na breadboard-u.

Simulacija: fajl `diagram.json` se može otvoriti u [Wokwi](https://wokwi.com/projects/new/arduino-uno). Wokwi nema ovaj senzor vode, pa ga zamenjuje potenciometar: na minimumu je „suvo" (0), a okretanjem naviše „mokro".

## Kako radi program (`sketch.ino`)

1. Dok je senzor suv (0), krov je zatvoren (servo na 0°).
2. Kad vrednost postane veća od 0: zujalica pisne, LED se upali, servo ide na 90° (krov otvoren).
3. Krov ostaje otvoren dok je senzor suv 3 sekunde zaredom (30 očitavanja po 100 ms). Tada se LED gasi i servo se vraća na 0°.

Uglovi `UGAO_ZATVOREN` i `UGAO_OTVOREN` i prag `PRAG_SUVO` podešavaju se na vrhu koda.

## Literatura

- Arduino Reference: https://www.arduino.cc/reference/en/
- Servo biblioteka: https://www.arduino.cc/reference/en/libraries/servo/
- Wokwi: https://wokwi.com/arduino
- Ideja projekta: eazytronic, „Rain Detector Project", https://www.youtube.com/shorts/m6XN934AXVI
