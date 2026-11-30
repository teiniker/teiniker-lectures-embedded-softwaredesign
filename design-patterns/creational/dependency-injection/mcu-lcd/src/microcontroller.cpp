#include <microcontroller.h>

void Microcontroller::setup()
{
    _display->clear();
    _display->print("Enter setup()");
}

void Microcontroller::loop()
{
    _display->print("Enter loop()");
}
