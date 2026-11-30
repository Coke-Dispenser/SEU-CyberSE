#pragma once
#include <iomanip>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <queue>
#include <string>
using namespace std;
const string CPUalgorithm[5]{ "FCFS", "RR", "SJF", "SRTF", "PRIORITY" };
struct Process
{
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int start_time;
    int finish_time;
    int turnround_time;
    int waiting_time;
};
string fin(string path, vector<Process>& Process_vector);
void calculate(vector<Process>& Process_vector);
void saveResults(string algorithm, const vector<Process>& Process_vector, string outputPath);
void FCFS(vector<Process>& Process_vector);
void RR(vector<Process>& Process_vector, int time_quantum);
void SJF(vector<Process>& Process_vector);
void SRTF(vector<Process>& Process_vector);
void PRIORITY(vector<Process>& Process_vector);
struct compareby_burst_time {
    bool operator()(const Process& a, const Process& b) {
        return a.burst_time > b.burst_time;
    }
};
struct compareby_remaining_time {
    bool operator()(const Process& a, const Process& b) {
        return a.remaining_time > b.remaining_time;
    }
};
struct compareby_priority {
    bool operator()(const Process& a, const Process& b) {
        return a.priority < b.priority;
    }
};