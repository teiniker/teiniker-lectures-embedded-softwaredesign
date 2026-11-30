#include <gtest/gtest.h>
#include <memory>
#include <lcd.h>
#include <microcontroller.h>


TEST(LCDTestGroup, PolymorphismTest) 
{
    // Setup
    Display* display = new LCD(40, 2);  // LCD "is a" Display (Upcast: inherently safe) 
    display->clear();
    
    // Exercise
    display->print("Hallo!");

    LCD* lcd = dynamic_cast<LCD*>(display); // Explicit Downcast
    
    // Verify
    ASSERT_NE(nullptr, lcd);
    EXPECT_STREQ("Hallo!", lcd->buffer());
    
    // Teardown
    delete display;
}

TEST(MicrocontrollerTestGroup, SetupTest)
{
    // Setup
    auto lcd = std::make_shared<LCD>(8, 2);
    Microcontroller mcu(lcd);   // Dependency Injection
    
    // Exercise
    mcu.setup();

    // Verify
    EXPECT_STREQ("Enter setup()", lcd->buffer());
}

TEST(MicrocontrollerTestGroup, LoopTest)
{
    // Setup
    auto lcd = std::make_shared<LCD>(16, 2);
    Microcontroller mcu(lcd);   // Dependency Injection
    mcu.setup();

    // Exercise
    mcu.loop();

    // Verify
    EXPECT_STREQ("Enter setup()Enter loop()", lcd->buffer());
}
