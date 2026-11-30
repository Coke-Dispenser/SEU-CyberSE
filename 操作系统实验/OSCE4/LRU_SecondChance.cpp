#include "LRU_SecondChance.h"

LRU_SecondChance::LRU_SecondChance(int size)
{
    frame_size = size;
    frames.resize(size);
    total_accesses = 0;
    page_faults = 0;
    clock_ptr = 0; 
}

void LRU_SecondChance::access(unsigned long pagenumber)
{
    total_accesses++;
    for (int i = 0; i < frame_size; i++)
    {
        if (frames[i].is_valid && frames[i].page_number == pagenumber)
        {
            frames[i].reference_bit = true;
            return;
        }
    }
    page_faults++;
    for (int i = 0; i < frame_size; i++)
    {
        if (!frames[i].is_valid)
        {
            frames[i].page_number = pagenumber;
            frames[i].reference_bit = true;
            frames[i].is_valid = true;
            clock_ptr = (clock_ptr + 1) % frame_size;
            return;
        }
    }
    int replace_index = -1;
    while (true)
    {
        if (frames[clock_ptr].reference_bit)
        {
            frames[clock_ptr].reference_bit = false;
            clock_ptr = (clock_ptr + 1) % frame_size;
        }
        else
        {
            replace_index = clock_ptr;
            clock_ptr = (clock_ptr + 1) % frame_size;
            break; 
        }
    }
    frames[replace_index].page_number = pagenumber;
    frames[replace_index].reference_bit = true;
}

double LRU_SecondChance::get_fault_rate() const
{
    if (total_accesses == 0) return 0.0;
    return (double)page_faults / total_accesses * 100.0;
}

long long LRU_SecondChance::get_page_faults() const
{
    return page_faults;
}