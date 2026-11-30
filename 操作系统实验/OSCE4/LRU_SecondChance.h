#pragma once
#include <vector>
#include "main.h"
class LRU_SecondChance
{
private:
    int frame_size;
    std::vector<SecondChanceFrame> frames;
    long long total_accesses;
    long long page_faults;
    int clock_ptr;
public:
    LRU_SecondChance(int size);
    void access(unsigned long pagenumber);
    double get_fault_rate() const;
    long long get_page_faults() const;
};