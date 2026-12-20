/*
 * ============================================================================
 *  Underwater Optical Wireless Communication (UOWC) System - RECEIVER
 *  (Upgraded / Improved Version)
 * ============================================================================
 *
 *  HOW THE PROJECT WORKS:
 *  This system receives 3-bit control data sent wirelessly through water using
 *  modulated infrared (IR) light instead of RF waves (which weaken quickly
 *  underwater) or acoustic waves (which are slow and high-latency).
 *
 *  End-to-End Signal Flow:
 *    1. On the Transmitter Arduino, three switches (SW1-SW3) select ON/OFF
 *       commands, mapped to unique 1-byte ASCII characters sent at 1200 baud.
 *    2. The serial data is modulated onto a 38 kHz carrier wave and transmitted
 *       through the water as IR light pulses via a BC547 driver and IR LED.
 *    3. On this Receiver side, a TSOP1738 IR receiver module detects the
 *       38 kHz pulses, filters out ambient light, strips the 38 kHz carrier
 *       (demodulation), and outputs clean digital serial data to Pin 0 (RX).
 *    4. This Arduino reads each incoming character from the serial buffer,
 *       matches it to the corresponding command, and turns LED1, LED2, or
 *       LED3 (Pins 4-6) ON or OFF accordingly.
 *
 *  Command Mapping:
 *    - '@' -> LED1 (Pin 4) ON   | '#' -> LED1 (Pin 4) OFF
 *    - '$' -> LED2 (Pin 5) ON   | 'w' -> LED2 (Pin 5) OFF
 *    - 'f' -> LED3 (Pin 6) ON   | '%' -> LED3 (Pin 6) OFF
 *
 *  Hardware Connections (Receiver):
 *    - Pin 0 (RX)  : Demodulated data output from TSOP1738
 *    - Pin 4       : LED1 (Yellow) via 330 ohm resistor to GND
 *    - Pin 5       : LED2 (Green)  via 330 ohm resistor to GND
 *    - Pin 6       : LED3 (Red)    via 330 ohm resistor to GND
 *    - TSOP1738    : VCC to 5V, GND to GND, OUT to Pin 0 (RX)
 *    - Note        : Disconnect Pin 0 (RX) while uploading code over USB.
 *
 *  Improvements Over Original Report Code:
 *    - Checks Serial.available() > 0 before reading to avoid invalid -1 reads.
 *    - Uses a clean switch statement that safely ignores noise/stray bytes.
 *    - Removes redundant d = 'a' assignment and blocking delay(100).
 * ============================================================================
 */

const int LED1 = 4; // Controlled by SW1 on transmitter
const int LED2 = 5; // Controlled by SW2 on transmitter
const int LED3 = 6; // Controlled by SW3 on transmitter

void setup() {
  // Configure LED pins as digital outputs and start with all LEDs OFF
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);

  // Start hardware UART at 1200 baud (must match transmitter baud rate)
  Serial.begin(1200);
}

void loop() {
  // Only read when at least one byte has arrived from the TSOP1738
  if (Serial.available() > 0) {
    char d = Serial.read();

    // Update the matching LED based on the received command character
    switch (d) {
      case '@': digitalWrite(LED1, HIGH); break; // SW1 pressed  -> LED1 ON
      case '#': digitalWrite(LED1, LOW);  break; // SW1 released -> LED1 OFF
      case '$': digitalWrite(LED2, HIGH); break; // SW2 pressed  -> LED2 ON
      case 'w': digitalWrite(LED2, LOW);  break; // SW2 released -> LED2 OFF
      case 'f': digitalWrite(LED3, HIGH); break; // SW3 pressed  -> LED3 ON
      case '%': digitalWrite(LED3, LOW);  break; // SW3 released -> LED3 OFF
      default:  break; // Ignore ambient noise, framing glitches, or unknown bytes
    }
  }
}
