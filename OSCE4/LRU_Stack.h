#pragma once
#include <list>
#include <unordered_map>
class LRU_Stack
{
private:
    int frame_size;
    std::list<unsigned long> frames;
    std::unordered_map<unsigned long, std::list<unsigned long>::iterator> hash_map;
    long long total_accesses;
    long long page_faults;
    int get(unsigned long pagenumber);
    void put(unsigned long pagenumber);
public:
    LRU_Stack(int size);
    void access(unsigned long pagenumber);
    double get_fault_rate() const;
    long long get_page_faults() const;
};