/**
 * AUTHORS
 *
 *   Matthew Brassard & David Pretty
 *
 * DESCRIPTION
 *
 *   Program handles LED Color based on a pattern of button presses and releases, setting the LED between red, green, amber and off.
 *
 * HARDWARE_IDENTIFICATION
 *
 *  LED + connected to Port A1
 *  LED - connected to Port A0
 *  Push Button connected to Pin D2
 *
 * STATE TABLE
 *
 *__________________: Push Button State :___________________
 * State        | Button Press | Next State     | LED Color
 * DEFAULT              0        DEFAULT          RED
 * DEFAULT              1        FIRST_PRESS      AMBER
 * FIRST_PRESS          0        FIRST_RELEASE    GREEN
 * FIRST_PRESS          1        FIRST_PRESS      AMBER
 * FIRST_RELEASE        0        FIRST_RELEASE    GREEN
 * FIRST_RELEASE        1        SECOND_PRESS     RED
 * SECOND_PRESS         0        SECOND_RELEASE   NONE
 * SECOND_PRESS         1        SECOND_PRESS     RED
 * SECOND_RELEASE       0        SECOND_RELEASE   NONE
 * SECOND_RELEASE       1        FINAL_PRESS      GREEN
 * FINAL_PRESS          0        DEFAULT          RED
 * FINAL_PRESS          1        FINAL_PRESS      GREEN
 *
 */

#define F_CPU 8000000
#include <util/delay.h>

#include <avr/io.h>

#define PORT_INPUT 0x00
#define PORT_OUTPUT 0xFF

#define DEBOUNCE_TIME 30

#define MASK_D2 1 << PD2

#define LED_GREEN 1 << PA0
#define LED_RED 1 << PA1
#define LED_OFF ~(1 << PA0 | 1 << PA1)

#define LED_WAIT 2000

#define AMBER_WAIT 5

typedef volatile uint8_t Pin;
typedef volatile uint8_t Port;
typedef uint8_t Mask;

void setLEDAmber(Port &port)
{
    port &= LED_OFF;
    port |= LED_RED;
    _delay_ms(AMBER_WAIT);
    port &= LED_OFF;
    port |= LED_GREEN;
    _delay_ms(AMBER_WAIT);
}

bool isClick(const Pin &pinInput, Mask maskInput, bool previousClick)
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

enum class PushButtonState
{
    DEFAULT,
    FIRST_PRESS,
    FIRST_RELEASE,
    SECOND_PRESS,
    SECOND_RELEASE,
    FINAL_PRESS
};

enum class LEDColorOutput
{
    RED,
    GREEN,
    AMBER,
    NONE
};

LEDColorOutput calculateButtonStateMachine(bool press, PushButtonState &currentState)
{
    LEDColorOutput output = {};
    switch (currentState)
    {
    case PushButtonState::DEFAULT:
        if (press)
        {
            currentState = PushButtonState::FIRST_PRESS;
            output = LEDColorOutput::AMBER;
        }
        else
        {
            output = LEDColorOutput::RED;
        }
        break;
    case PushButtonState::FIRST_PRESS:
        if (press)
        {
            output = LEDColorOutput::AMBER;
        }
        else
        {
            currentState = PushButtonState::FIRST_RELEASE;
            output = LEDColorOutput::GREEN;
        }
        break;
    case PushButtonState::FIRST_RELEASE:
        if (press)
        {
            currentState = PushButtonState::SECOND_PRESS;
            output = LEDColorOutput::RED;
        }
        else
        {
            output = LEDColorOutput::GREEN;
        }
        break;
    case PushButtonState::SECOND_PRESS:
        if (press)
        {
            output = LEDColorOutput::RED;
        }
        else
        {
            currentState = PushButtonState::SECOND_RELEASE;
            output = LEDColorOutput::NONE;
        }
        break;
    case PushButtonState::SECOND_RELEASE:
        if (press)
        {
            currentState = PushButtonState::FINAL_PRESS;
            output = LEDColorOutput::GREEN;
        }
        else
        {
            output = LEDColorOutput::NONE;
        }
        break;
    case PushButtonState::FINAL_PRESS:
        if (press)
        {
            output = LEDColorOutput::GREEN;
        }
        else
        {
            currentState = PushButtonState::DEFAULT;
            output = LEDColorOutput::RED;
        }
        break;
    }
    return output;
}

void setLEDColor(Port &port, LEDColorOutput color)
{
    switch (color)
    {
    case LEDColorOutput::RED:
        port &= LED_OFF;
        port |= LED_RED;
        break;
    case LEDColorOutput::AMBER:
        setLEDAmber(port);
        break;
    case LEDColorOutput::GREEN:
        port &= LED_OFF;
        port |= LED_GREEN;
        break;
    case LEDColorOutput::NONE:
        port &= LED_OFF;
        break;
    }
}

int main(void)
{
    DDRA = PORT_OUTPUT;
    DDRB = PORT_OUTPUT;
    DDRC = PORT_OUTPUT;
    DDRD = PORT_INPUT;

    bool press = false;
    PushButtonState buttonState = PushButtonState::DEFAULT;
    LEDColorOutput color = LEDColorOutput::RED;

    while (true)
    {
        press = isClick(PIND, MASK_D2, press);
        color = calculateButtonStateMachine(press, buttonState);
        setLEDColor(PORTA, color);
    }

    return 0;
}
