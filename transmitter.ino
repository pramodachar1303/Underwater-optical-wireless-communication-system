/*
 * ============================================================================
 *  Underwater Optical Wireless Communication (UOWC) System - TRANSMITTER
 *  (Upgraded / Improved Version)
 * ============================================================================
 *
 *  HOW THE PROJECT WORKS:
 *  This system sends 3-bit control data wirelessly through water using
 *  modulated infrared (IR) light instead of RF waves (which weaken quickly
 *  underwater) or acoustic waves (which are slow and high-latency).
 *
 *  End-to-End Signal Flow:
 *    1. Three switches (SW1-SW3) on this Transmitter Arduino select ON/OFF
 *       commands for three corresponding LEDs on the Receiver Arduino.
 *    2. Each switch state is mapped to a unique 1-byte ASCII character and
 *       transmitted via hardware UART (Pin 1 / TX) at 1200 baud.
 *    3. At the same time, Pin 9 generates a continuous 38 kHz square-wave
 *       carrier using tone(). Combining the serial data with the 38 kHz
 *       carrier drives an IR LED through a BC547 NPN transistor.
 *    4. The modulated IR pulses travel through the water medium to the
 *       receiver side.
 *    5. A TSOP1738 IR receiver module filters out ambient light, removes
 *       the 38 kHz carrier (demodulation), and outputs clean serial data
 *       to the Receiver Arduino's RX pin (Pin 0).
 *    6. The Receiver Arduino decodes each character and turns LED1, LED2,
 *       or LED3 (Pins 4-6) ON or OFF accordingly.
 *
 *  Command Mapping:
 *    - SW1 (A0): LOW -> '@' (LED1 ON)  | HIGH -> '#' (LED1 OFF)
 *    - SW2 (A1): LOW -> '$' (LED2 ON)  | HIGH -> 'w' (LED2 OFF)
 *    - SW3 (A2): LOW -> 'f' (LED3 ON)  | HIGH -> '%' (LED3 OFF)
 *
 *  Hardware Connections (Transmitter):
 *    - Pin 9       : 38 kHz carrier output to IR LED driver stage
 *    - Pin 1 (TX)  : 1200 baud serial data to BC547 base (via 1k resistor)
 *    - A0, A1, A2  : Switches SW1, SW2, SW3 connected to GND
 *    - Note        : Disconnect Pin 1 (TX) while uploading code over USB.
 *
 *  Improvements Over Original Report Code:
 *    - Uses INPUT_PULLUP so switch pins never float (safe with external 10k).
 *    - Uses Serial.write() to send 1 clean byte instead of Serial.println().
 *    - Uses a 50 ms delay (~150 ms full cycle vs ~3 s) so response is fast
 *      while still giving the TSOP1738 AGC quiet gaps between bursts.
 * ============================================================================
 */

const int CARRIER_PIN = 9; // Generates 38 kHz carrier wave for TSOP1738
const int SW1 = A0;        // Controls LED1 on receiver
const int SW2 = A1;        // Controls LED2 on receiver
const int SW3 = A2;        // Controls LED3 on receiver

void setup() {
  // Start hardware UART at 1200 baud (must match receiver baud rate)
  Serial.begin(1200);

  // Start continuous 38 kHz square wave so TSOP1738 recognizes the signal
  // and rejects steady ambient room/sunlight interference
  tone(CARRIER_PIN, 38000);

  // Enable internal pull-up resistors: unpressed switch reads HIGH,
  // pressed switch (connected to GND) reads LOW
  pinMode(SW1, INPUT_PULLUP);
  pinMode(SW2, INPUT_PULLUP);
  pinMode(SW3, INPUT_PULLUP);
}

void loop() {
  // Read each switch and send a single ASCII command byte over IR.
  // A 50 ms pause between bytes gives the TSOP1738 AGC time to reset.
  Serial.write(digitalRead(SW1) == LOW ? '@' : '#');
  delay(50);

  Serial.write(digitalRead(SW2) == LOW ? '$' : 'w');
  delay(50);

  Serial.write(digitalRead(SW3) == LOW ? 'f' : '%');
  delay(50);
}
