#include "soc/gpio_reg.h"

const int LED_PIN = 2;

void setup() {
  // setup code- runs once
  Serial.begin(115200); // Baud rate- need to agree ahead of time

  // Enable GPIO2 as output- set bit 2 in the "enable" register, declare intent

  REG_WRITE(GPIO_ENABLE_W1TS_REG, 1 << LED_PIN);
  Serial.println("Lesson 1 blink (raw registers) starting...");
}

void loop() {
  // main code- runs in a loop

  // Turn ON: write a 1 to bit 2 of the "set" register
  REG_WRITE(GPIO_OUT_W1TS_REG, 1 << LED_PIN);
  Serial.println("LED ON");

  delay(100); 

  // Turn OFF: write a 1 to bit 2 of the "clear" register
  REG_WRITE(GPIO_OUT_W1TC_REG, 1 << LED_PIN);
  Serial.println("LED OFF");

  delay(100);
}

/* Explanation:

The chip has a bank of memory addresses that aren't normal RAM — they're wired directly to physical hardware. GPIO_OUT_W1TS_REG ("Write 1 To Set") is one such address.
Every bit in that 32-bit address corresponds to one GPIO pin.
1 << LED_PIN is just "put a 1 in bit position 2, zeros everywhere else" — pure bitwise shift, no hardware meaning on its own. Writing that value to the register physically flips a transistor connected to pin 2. 
There's no "LED" concept in the hardware at all — the chip just sets a voltage on a wire; everything else (LED, resistor, blinking pattern) is your circuit's interpretation of that voltage.

Why separate SET and CLEAR registers instead of one register you read-modify-write? 
Imagine two pins get toggled by two different parts of your program (or an interrupt) at nearly the same instant.
If you did currentValue = read(); currentValue |= newBit; write(currentValue), there's a race — you could read a stale value and stomp someone else's change in between.
Write-1-to-set/clear registers are atomic: one instruction, no read needed, no race. 
This is a real embedded design pattern, not an ESP32 quirk — STM32 has the equivalent (BSRR register, same exact "set"/"reset" split).

*/