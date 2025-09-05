/**
* DESCRIPTION OF FILE (THIS IS A TEMPLATE CHANGE THIS)
* \file   template.cpp
* \author Matthew Brassard & David Pretty
* \date   DAY/MONTH/YEAR
* Created 09/09/2025
*/

#define F_CPU 8000000
#include <util/delay.h>

#include <avr/io.h> 

#define PORT_INPUT 0x00
#define PORT_OUTPUT 0xFF

#define DEBOUNCE_TIME 10u

typedef volatile uint8_t Port;
typedef uint8_t Mask;

/**
 * Debounce system for input
 * @param {Port} portInput - Port that will be read .
 * @param {Mask} maskInput - Mask for the pin that will be read.
 * @param {bool} previousCLick - Previous input to not repeat debounce timer.
 * @returns {bool} Whether the click is valid or not.
 */

bool isClick(const Port& portInput, const Mask& maskInput, bool previousClick = false){
    if (portInput & maskInput){
        if (previousClick) {
            return true;
        }

        _delay_ms(DEBOUNCE_TIME);
        
        return (portInput & maskInput);
    }

    return false;
}

/*
 * Main Function
*/
int main(void) {
    // Initialize ports
    DDRA = PORT_OUTPUT; 
    DDRB = PORT_OUTPUT; 
    DDRC = PORT_OUTPUT; 
    DDRD = PORT_OUTPUT; 
    
    //main loop
    while(true) {

    
    }

    return 0;
}
