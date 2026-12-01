#include <Arduino.h>
#include "destroyer.h" // Include the Destroyer class header

// Create a Destroyer instance with a maximum of 5 boots
// and using GPIO 0 as the reset pin
Destroyer destroyer(5, 0); // (maxBoots, resetPin)

void setup() {
    Serial.begin(115200);
    delay(500);

    destroyer.begin(); // Initialize the Destroyer to check boot count and handle reset/lockdown

    // Your setup code here
}

void loop() {
    // Your loop code here
}