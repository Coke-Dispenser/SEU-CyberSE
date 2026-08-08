#pragma once
#include <vector>
#include <climits>
#include "main.h"
class LRU_Counter
{
private:
    int frame_size;
    vector<CounterFrame> frames;
    long long global_time;
    long long total_accesses;
    long long page_faults;

public:
    LRU_Counter(int size);
    void access(unsigned long pagenumber);
    void reset();
    double get_fault_rate() const;
    long long get_page_faults() const;
};
