#pragma once
#include <iostream>
using namespace std;
struct CounterFrame 
{
    unsigned long page_number = 0;
    long long last_access_time = 0;
    bool is_valid = false;
};
struct ARBFrame
{
    unsigned long page_number = 0;
    unsigned char shift_register = 0x00;
    bool is_valid = false;
};
struct SecondChanceFrame 
{
    unsigned long page_number = 0;
    bool reference_bit = false;
    bool is_valid = false;
};

