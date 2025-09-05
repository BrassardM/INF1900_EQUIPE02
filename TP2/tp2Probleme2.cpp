/**
* DESCRIPTION OF FILE (THIS IS A TEMPLATE CHANGE THIS)
* \file   tp2Probleme2.cpp
* \author Matthew Brassard & David Pretty
* \date   05/09/2025
* Created 02/09/2025
*/

#define F_CPU 8000000
#include <util/delay.h>

#include <avr/io.h> 

#define PORT_INPUT 0x00
#define PORT_OUTPUT 0xFF

#define DEBOUNCE_TIME 10u

#define MASK_D2 1 << DDD2

#define LED_GREEN 1 
#define LED_RED 1 << DDA1 
#define LED_OFF 0

#define LED_WAIT 2000

#define AMBER_WAIT 5

typedef volatile uint8_t Port;
typedef uint8_t Mask;

void ledAmber(Port& port){
    port = LED_RED;
    _delay_ms(AMBER_WAIT);
    port = LED_GREEN;
    _delay_ms(AMBER_WAIT);
} 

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

enum class LEDColorState {RED, GREEN, NONE};

/**
* Machine that returns after third release.
* @param {bool} buttonStateInput - If the button is released.
* @param {LEDColorState} currentState - Current LEDColorState state.
* 
* _____________: TABLE :______________
* State          | In | Next State     
* RED             0    RED             
* RED             1    GREEN           
* GREEN           0    GREEN           
* GREEN           1    NONE            
* NONE            0    NONE            
* NONE            1    RED             
*/

void calculateLEDColorStateMachine(bool buttonStateInput, LEDColorState& currentState){
    switch (currentState){
        case LEDColorState::RED:
            if(buttonStateInput){
                currentState = LEDColorState::GREEN;
            }
            break;
        case LEDColorState::GREEN:
            if(buttonStateInput){
                currentState = LEDColorState::NONE;
            }
            break;
        case LEDColorState::NONE:
            if(buttonStateInput){
                currentState = LEDColor::RED;
            }
            break;
    }
}

/**
* Function that changes LED color based on state and whether the button is pressed.
* @param {Port} port - Port that contains the LED.
* @param {LEDColorState} color - Contains the state of the LED.
* @param {bool} pressed - Whether the button is pressed. 
*/
void setLEDColor(Port& port, LEDColorState color, bool pressed){
    switch (color){
        case(LEDColorState::RED) : 
        if (pressed) 
            ledAmber(port);
        else 
            port = LED_RED;
        break;
        case(LEDColorState::GREEN) : 
        if (pressed) 
            port = LED_RED;
        else 
            port = LED_GREEN;
        break;
        case(LEDColorState::NONE) : 
            if (pressed) 
            port = LED_GREEN;
        else 
            port = LED_NONE;
        break;
    }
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
    ButtonState buttonState = ButtonState::RELEASED;
    LEDColorState ledColorState = LEDColorState::RED;

    //main loop
    while(true) {
        click = isClick(PIND, MASK_D2, click);
        released = calculateButtonStateMachine(click,buttonState);
        calculateLEDColorStateMachine(released,ledColorState);
        setLEDColor(PORTA, ledColorState, click);
    }

    return 0;
}
