#pragma once
#pragma once
#include <vector>
#include "main.h" 
class LRU_ARB
{
private:
    int frame_size;
    std::vector<ARBFrame> frames;
    long long total_accesses;
    long long page_faults;
    int tick_count;
    int PERIOD;
    void shift_all_registers(); 

public:
    LRU_ARB(int size,int PERIOD);
    void access(unsigned long pagenumber);
    double get_fault_rate() const;
    long long get_page_faults() const;
};