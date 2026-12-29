# Home-Automation-System-Tinkercad
<p align="center"><img src="output.png" width="500"></p>

## Overview
Simulated a home automation system in Tinkercad using Arduino Uno R3, sensors, and actuators.
-	Duration: Dec 2022
-	Role: IoT Developer
-	Skills: C++
-	Software: Tinkercad
-	Hardware: Arduino Uno R3, Resistors (2kΩ, 220Ω, 10kΩ, 1MΩ), LEDs, TMP36 (Temperature Sensor), Photoresistor, Piezo Buzzer, Capacitive Sensor, HC-SR04 (Ultrasonic Sensor), LCD

## Project Functionalities
### Light Detection
- If Photoresistor value is <550, 
	- Serial monitor: LDR has sensed that it is NIGHT, the value is: *value*...Good evening Sir/ Madam!
	- White LED turns on
- Else, 
	- Serial Monitor: LDR has sensed that it is MORNING, the value is: *value*...Good morning Sir/ Madam!
	- White LED remains off 

### Temperature Detection
- If TMP36 has sensed >35°C, 
	- Serial Monitor: Temperature is HIGH; degree is *value*...Oh my! It's so hot!
	- Green LED flashes every 0.5 seconds
	- LCD: displays Degree C = *value*
- If TMP36 has sensed <16°C, 
	- Serial Monitor: Temperature is LOW; degree is *value*...Brrrr....It's cold!
	- Green LED flashes every 2 seconds
	- LCD: displays Degree C = *value*
- If TMP36 sensed between 17°C to 34°C,
	-  Serial Monitor: Temperature is NORMAL; Degree is *value*...Love the cooling weather!
	- Green LED flashes every second
	- LCD: displays Degree C = *value*

### Rain Detection
- If Capacitive Sensor value >70,
	- Serial Monitor: Capacitive sensor has sensed light rain...Remember to keep the laundry!
	- Blue LED turns on
- Else,
	- Serial Monitor: Capacitive sensor knows that it's still sunny!
	- White LED remains off 

### Movement Detection
- If the HC-SR04 value > 35cm,
	- Serial Monitor: Ultrasonic sensor has DETECTED TARGET within *value* cm range...Careful, might be a stranger!
	- Piezo Buzzer emits sound
	- Yellow LED flashes every second
- Else,
	- Serial Monitor: Ultrasonic sensor has DETECTED NO TARGET within *value* cm range...You're safe from any stranger danger!" 
	 - Piezo Buzzer emits no sound
	- Yellow LED remains off
