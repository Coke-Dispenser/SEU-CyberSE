#include "LRU_ARB.h"

LRU_ARB::LRU_ARB(int size,int period)
{
    frame_size = size;
    frames.resize(size);
    total_accesses = 0;
    page_faults = 0;
    tick_count = 0;
    PERIOD = period;
}
void LRU_ARB::shift_all_registers()
{
    for (int i = 0; i < frame_size; i++)
    {
        if (frames[i].is_valid)
        {
            frames[i].shift_register >>= 1; 
        }
    }
}
void LRU_ARB::access(unsigned long pagenumber)
{
    total_accesses++;
    tick_count++;
    for (int i = 0; i < frame_size; i++)
    {
        if (frames[i].is_valid && frames[i].page_number == pagenumber)
        {
            frames[i].shift_register |= 0x80;
            if (tick_count >= PERIOD) 
            {
                shift_all_registers();
                tick_count = 0;
            }
            return;
        }
    }
    page_faults++; 
    for (int i = 0; i < frame_size; i++)
    {
        if (!frames[i].is_valid)
        {
            frames[i].page_number = pagenumber;
            frames[i].is_valid = true;
            frames[i].shift_register = 0x80; 
            if (tick_count >= PERIOD) 
            {
                shift_all_registers();
                tick_count = 0;
            }
            return;
        }
    }
    unsigned char oldest_history = 0xFF;
    int replace_index = 0;
    for (int i = 0; i < frame_size; i++)
    {
        if (frames[i].shift_register < oldest_history)
        {
            oldest_history = frames[i].shift_register;
            replace_index = i;
        }
    }
    frames[replace_index].page_number = pagenumber;
    frames[replace_index].shift_register = 0x80; 
    if (tick_count >= PERIOD) {
        shift_all_registers();
        tick_count = 0;
    }
}
double LRU_ARB::get_fault_rate() const
{
    if (total_accesses == 0) return 0.0;
    return (double)page_faults / total_accesses * 100.0;
}
long long LRU_ARB::get_page_faults() const
{
    return page_faults;
}