/**
 * AUTHORS
 *
 *   Matthew Brassard & David Pretty
 *
 * DESCRIPTION
 *
 * Program handles LED Color based on a sequence of three button releases, turning green for 2 seconds on the last release.
 *
 * HARDWARE_IDENTIFICATION
 *
 *  LED + connected to Port A1
 *  LED - connected to Port A0
 *  Push Button connected to Pin D2
 *
 * STATE TABLES
 *
 * _____________: BUTTON STATE :_____________
 * State    | Push Button | Next State | Released
 * PRESSED         0        UNPRESSED       1
 * PRESSED         1        PRESSED         0
 * UNPRESSED       0        UNPRESSED       0
 * UNPRESSED       1        PRESSED         0
 *
 * ____________: Counter State :_____________
 * State          | Button Released | Next State     | Green LED
 * DEFAULT                0           DEFAULT              0
 * DEFAULT                1           FIRST_RELEASE        0
 * FIRST_RELEASE          0           FIRST_RELEASE        0
 * FIRST_RELEASE          1           SECOND_RELEASE       0
 * SECOND_RELEASE         0           SECOND_RELEASE       0
 * SECOND_RELEASE         1           DEFAULT              1
 */

#define F_CPU 8000000
#include <util/delay.h>

#include <avr/io.h>

#define PORT_INPUT 0x00
#define PORT_OUTPUT 0xFF

#define DEBOUNCE_TIME 30

#define MASK_D2 1 << PD2

#define LED_GREEN 1 << PA0
#define LED_OFF ~(1 << PA0)

#define LED_WAIT 2000

typedef volatile uint8_t Port;
typedef uint8_t Mask;

bool isClick(const Port &pinInput, Mask maskInput, bool previousClick)
{
    if (pinInput & maskInput)
    {
        if (previousClick)
        {
            return true;
        }

        _delay_ms(DEBOUNCE_TIME);

        return (pinInput & maskInput);
    }

    return false;
}

enum class ButtonState
{
    PRESSED,
    UNPRESSED
};

bool calculateButtonStateMachine(bool click, ButtonState &currentState)
{
    switch (currentState)
    {
    case ButtonState::UNPRESSED:
        if (click)
        {
            currentState = ButtonState::PRESSED;
        }
        break;
    case ButtonState::PRESSED:
        if (!click)
        {
            currentState = ButtonState::UNPRESSED;
            return true;
        }
        break;
    }
    return false;
}

enum class LEDCounter
{
    DEFAULT,
    FIRST_RELEASE,
    SECOND_RELEASE
};

bool calculateLEDCounterMachine(bool buttonStateInput, LEDCounter &currentState)
{
    switch (currentState)
    {
    case LEDCounter::DEFAULT:
        if (buttonStateInput)
        {
            currentState = LEDCounter::FIRST_RELEASE;
        }
        break;
    case LEDCounter::FIRST_RELEASE:
        if (buttonStateInput)
        {
            currentState = LEDCounter::SECOND_RELEASE;
        }
        break;
    case LEDCounter::SECOND_RELEASE:
        if (buttonStateInput)
        {
            currentState = LEDCounter::DEFAULT;
            return true;
        }
        break;
    }
    return false;
}

void setLEDColor(bool LEDCounterInput)
{
    if (LEDCounterInput)
    {
        PORTA |= LED_GREEN;
        _delay_ms(LED_WAIT);
        PORTA &= LED_OFF;
    }
}

int main(void)
{
    // Initialize ports
    DDRA = PORT_OUTPUT;
    DDRB = PORT_OUTPUT;
    DDRC = PORT_OUTPUT;
    DDRD = PORT_INPUT;

    // Initialize variables
    bool click = false;
    bool released = false;
    bool counterStateOutput = false;
    ButtonState buttonState = ButtonState::UNPRESSED;
    LEDCounter ledState = LEDCounter::DEFAULT;

    // main loop
    while (true)
    {
        click = isClick(PIND, MASK_D2, click);
        released = calculateButtonStateMachine(click, buttonState);
        counterStateOutput = calculateLEDCounterMachine(released, ledState);

        setLEDColor(counterStateOutput);
    }

    return 0;
}
