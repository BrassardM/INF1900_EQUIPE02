/**
* AUTHORS
* 
*   Matthew Brassard & David Pretty
* 
* DESCRIPTION
*          
*   starts here
* 
* HARDWARE_IDENTIFICATION 
* 
*   starts here
*   
*/

#define F_CPU 8000000
#include <util/delay.h>

#include <avr/io.h> 

#define PORT_INPUT 0x00
#define PORT_OUTPUT 0xFF

#define DEBOUNCE_TIME 30

typedef volatile uint8_t Port;
typedef volatile uint8_t Pin;
typedef uint8_t Mask;

bool isClick(const Pin& pinInput, const Mask& maskInput, bool previousClick){
    if (pinInput & maskInput){
        if (previousClick) {
            return true;
        }

        _delay_ms(DEBOUNCE_TIME);
        
        return (pinInput & maskInput);
    }

    return false;
}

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
