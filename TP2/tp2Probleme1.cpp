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

#define MASK_D2 1 << DDD2

#define LED_GREEN 1 
#define LED_OFF 0

#define LED_WAIT 2000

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

enum class ButtonState {PRESSED, RELEASED};

/**
* Machine that returns true solely when click is released.
* @param {bool} click - Input for state machine.
* @param {ButtonState} currentState - Current button state.
* @returns {bool} Whether the machine has been released or not.
* 
*____________: TABLE :____________ 
* State    | In | Next State | Out
* PRESSED    0    RELEASED     1
* PRESSED    1    PRESSED      0
* RELEASED   0    RELEASED     0
* RELEASED   1    PRESSED      0
*/

bool calculateButtonStateMachine(bool click, ButtonState& currentState){
    switch(currentState){
        case ButtonState::RELEASED:
            if(click){
                currentState = ButtonState::PRESSED;
            }
            break;
        case ButtonState::PRESSED:
            if(!click){
                currentState = ButtonState::RELEASED;
                return true;
            }
            break;
    }
    return false;
}

enum class LEDCounter {DEFAULT, FIRST_RELEASE, SECOND_RELEASE};

/**
* Machine that returns after third release.
* @param {bool} buttonStateInput - If the button is released.
* @param {LEDCounter} currentState - Current LEDCounter state.
* @returns {bool} Whether the third release has occured.
* 
* ________________: TABLE :_________________
* State          | In | Next State     | Out
* DEFAULT          0    DEFAULT          0
* DEFAULT          1    FIRST_RELEASE    0
* FIRST_RELEASE    0    FIRST_RELEASE    0
* FIRST_RELEASE    1    SECOND_RELEASE   0
* SECOND_RELEASE   0    SECOND_RELEASE   0
* SECOND_RELEASE   1    DEFAULT          1
*/

bool calculateLEDCounterMachine(bool buttonStateInput, LEDCounter& currentState){
    switch (currentState){
        case LEDCounter::DEFAULT:
            if(buttonStateInput){
                currentState = LEDCounter::FIRST_RELEASE;
            }
            break;
        case LEDCounter::FIRST_RELEASE:
            if(buttonStateInput){
                currentState = LEDCounter::SECOND_RELEASE;
            }
            break;
        case LEDCounter::SECOND_RELEASE:
            if(buttonStateInput){
                currentState = LEDCounter::DEFAULT;
                return true;
            }
            break;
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
    DDRD = PORT_INPUT; 
    
    // Initialize variables
    bool click = false;
    bool released = false;
    bool ledOn = false;
    ButtonState buttonState = ButtonState::RELEASED;
    LEDCounter ledState = LEDCounter::DEFAULT;

    //main loop
    while(true) {
        click = isClick(PIND, MASK_D2, click);
        released = calculateButtonStateMachine(click,buttonState);
        ledOn = calculateLEDCounterMachine(released,ledState);
        
        if (ledOn) {
            PORTA = LED_GREEN;
            _delay_ms(LED_WAIT);
            PORTA = LED_OFF;
        }
    }

    return 0;
}
