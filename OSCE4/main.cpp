#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "LRU_Counter.h"
#include "LRU_Stack.h"
#include "LRU_ARB.h"
#include "LRU_SecondChance.h"
using namespace std;
const int PAGE_SIZE_BITS = 12;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string addr_str;
    char access_type;
    vector<unsigned long> page_sequence;
    while (cin >> addr_str >> access_type)
    {
        unsigned long address = stoul(addr_str.substr(2), nullptr, 16);
        unsigned long page_number = address >> PAGE_SIZE_BITS;
        page_sequence.push_back(page_number);
    }
    if (page_sequence.empty()) {
        cout << "未读取到任何页面访问数据！" << endl;
        return 1;
    }
    vector<int> test_frame_sizes = { 4, 8, 16, 32, 64, 128, 256 };
    cout << "=================================================================================\n";
    cout << left << setw(12) << "Frame Size"
        << setw(16) << "LRU-Counter(%)"
        << setw(16) << "LRU-Stack(%)"
        << setw(16) << "LRU-ARB(%)"
        << setw(16) << "LRU-SecondChance(%)" << "\n";
    cout << "=================================================================================\n";
    cout << fixed << setprecision(2);
    for (int size : test_frame_sizes)
    {
        LRU_Counter         sim_counter(size);
        LRU_Stack           sim_stack(size);
        LRU_ARB             sim_arb(size,4);
        LRU_SecondChance    sim_sc(size);
        for (unsigned long page : page_sequence)
        {
            sim_counter.access(page);
            sim_stack.access(page);
            sim_arb.access(page);
            sim_sc.access(page);
        }
        cout << left << setw(12) << size
            << setw(16) << sim_counter.get_fault_rate()
            << setw(16) << sim_stack.get_fault_rate()
            << setw(16) << sim_arb.get_fault_rate()
            << setw(16) << sim_sc.get_fault_rate() << "\n";
    }
    cout << "=================================================================================\n";
    cout << "测试总页面访问次数: " << page_sequence.size() << endl;
    return 0;
}