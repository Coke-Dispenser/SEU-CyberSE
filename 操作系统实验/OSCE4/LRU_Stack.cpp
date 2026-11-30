#include "LRU_Stack.h"
LRU_Stack::LRU_Stack(int size)
{
    frame_size = size;
    total_accesses = 0;
    page_faults = 0;
}

int LRU_Stack::get(unsigned long pagenumber)
{
    auto it = hash_map.find(pagenumber);
    if (it == hash_map.end())
    {
        return 0; 
    }
    frames.splice(frames.begin(), frames, it->second);
    hash_map[pagenumber] = frames.begin();
    return 1;
}
void LRU_Stack::put(unsigned long pagenumber)
{
    page_faults++;
    if (hash_map.size() == frame_size)
    {
        unsigned long last = frames.back();
        hash_map.erase(last);
        frames.pop_back();
    }
    frames.push_front(pagenumber);
    hash_map[pagenumber] = frames.begin();
}
void LRU_Stack::access(unsigned long pagenumber)
{
    total_accesses++;
    if (!get(pagenumber))
    {
        put(pagenumber);
    }
}
double LRU_Stack::get_fault_rate() const
{
    if (total_accesses == 0) return 0.0;
    return (double)page_faults / total_accesses * 100.0;
}
long long LRU_Stack::get_page_faults() const
{
    return page_faults;
}