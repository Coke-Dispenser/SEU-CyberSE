#include "LRU_Counter.h"
LRU_Counter::LRU_Counter(int size)
{
    frame_size = size;
    frames.resize(size);
    global_time = 0;
    total_accesses = 0;
    page_faults = 0;
}
void LRU_Counter::access(unsigned long pagenumber)
{
    global_time++;
    total_accesses++;
    for (int i = 0; i < frame_size; i++)
    {
        if (frames[i].is_valid && frames[i].page_number == pagenumber)
        {
            frames[i].last_access_time = global_time;
            return;
        }
    }
    page_faults++;
    for (int i = 0; i < frame_size; i++)
    {
        if (!frames[i].is_valid)
        {
            frames[i].page_number = pagenumber;
            frames[i].last_access_time = global_time;
            frames[i].is_valid = true;
            return;
        }
    }
    int oldest_time = INT_MAX;
    int replace_index = 0;
    for (int i = 0; i < frame_size; i++)
    {
        if (frames[i].last_access_time < oldest_time)
        {
            oldest_time = frames[i].last_access_time;
            replace_index = i;
        }
    }
    frames[replace_index].page_number = pagenumber;
    frames[replace_index].last_access_time = global_time;
}
void LRU_Counter::reset()
{
    global_time = 0;
    total_accesses = 0;
    page_faults = 0;
    for (auto& f : frames)
    {
        f.is_valid = false;
        f.page_number = 0;
        f.last_access_time = 0;
    }
}
double LRU_Counter::get_fault_rate() const
{
    if (total_accesses == 0)
        return 0.0;
    return (double)page_faults / total_accesses * 100.0;
}
long long LRU_Counter::get_page_faults() const
{
    return page_faults;
}