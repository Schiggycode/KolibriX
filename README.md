# Kolibri X
## Funktion 
-  Ein Finger liegt zwischen IR-LED und Fototransistor. Das kleine Signal wird mit einem OPV (LM358) gefiltert (Hochpass und Tiefpass). und Verstärkt. Der Nano erkennt die Pulsschläge, berechnet die Herzfrequenz in in Schlägen pro Minute und Zeigt Wert und Pulskurve am OLED. Eine LED blinkt im Takt.
## Hauptbauteile
- IR-LED: LD274-3 (Datasheet: https://www.thierry-lequeu.fr/data/LD274.pdf)
- Fototransistor: SFH 300 FA (Datasheet: https://look.ams-osram.com/m/1e4eaa790dbf03e9/original/SFH-300-FA.pdf)
- Arduino Nano (Datasheet: https://docs.arduino.cc/resources/datasheets/A000005-datasheet.pf)
- OPV: LM358 (Datasheet: https://www.onsemi.com/download/data-sheet/pdf/lm358-d.pdf)
## TO-DO
- Eigene Platine erstellen (Sensor- und Verstärkerplatine mit Anschluss für OLED und Arduino Nano)
- 3D Design des Fingerklipsers (Prototyp mit Kabeln zu externer Platine?)
- Messaufgaben (Signal vor und nach jeder Verstärkerstufe messen (Oszilloskop), Verstärkung und Grenzfrequenz messen und mit der Rechnung vergleichen)
## Berechnungen und Werte aus dem Datenblatt
### IR-LED LD274-3
- Durchlassspannung: $U_F = 1{,}3 \dots 1{,}9\,\text{V}$, gewählt: $U_{F,\text{gew}} = 1{,}6\,\text{V}$
- Durchlassstrom: $I_{F,\text{max}} = 100\,\text{mA}$, gewählt: $I_{F,\text{gew}} = 25\,\text{mA}$
- Vorwiderstand:

$$
R_{LD} = \frac{U_B - U_{F,\text{gew}}}{I_{F,\text{gew}}} = \frac{5\,\text{V} - 1{,}6\,\text{V}}{25\,\text{mA}} = 136\,\Omega
$$

- Gewählt (E24): $R_{LD} = 130\,\Omega$

https://www.onsemi.com/design/technical-documentation

Tests
Messen des Fotostrom durch den Finger (Ohne Abschirmung)
Ziel war es, den Fotostrom des SFH 300 FA mit eingelegtem Finger zu bestimmen, um den Arbeitswiderstand R2 zu dimensionieren. Dazu wurde die IR-LED LD 274-3 über 130Ω Vorwiderstand an 5 V betrieben und der Emitter des Fototransistors über einen 10-kΩ-Messwiderstand an GND gelegt. Mit dem Multimeter (DC-Volt) wurden am Messwiderstand 200 bis 250 mV gemessen. Daraus ergibt sich nach I = U / R ein Fotostrom von 20 bis 25 µA. Für eine Sensorspannung von ca. 2,2 V folgt R2 = 2,2 V / 20 µA = 110 kΩ, gewählt wurde der Normwert 100 kΩ. Die Schwankung des Messwerts stammt vermutlich von Fingerbewegung und Druck, nicht vom Puls selbst
