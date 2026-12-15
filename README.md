# Burglar Alarm

An Arduino UNO detects motion and sounds a siren. A Java app on the computer arms and disarms it over a USB cable.

## Parts

- Arduino UNO R3
- PIR motion sensor — pin 2
- LED module — pin 7
- Passive buzzer — pin 8
- Jumper wires and a USB cable

Connect each module's V to 5V and G to GND.

## Run it

1. Open `burglar_alarm.ino` in the Arduino IDE, choose Arduino UNO and the port, click **Upload**, then close the Serial Monitor.
2. Keep `jSerialComm.jar` in this folder.
3. Compile and run:

```
javac -cp jSerialComm.jar *.java
java -cp "jSerialComm.jar;." BurglarAlarm
```

On Mac or Linux use `:` instead of `;`.

4. Pick the port, click **Connect**, then **ARM**. Wave in front of the PIR: the buzzer sounds and the app shows `ALARM`. Click **DISARM** to stop.

## Messages (9600 baud, one per line)

- Java sends: `ARM`, `DISARM`, `TEST`
- Arduino replies: `READY`, `OK ARM`, `STATE:DISARMED|ARMED|ALARM`, `MOTION:0|1`, `ERR UNKNOWN_COMMAND`

## Project website

A page with the photos, demo video, code preview and downloads is in `../website/` — open `../website/index.html`.
