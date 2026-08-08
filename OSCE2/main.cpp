#include "CSA.h"
int main() {
    string outputFile = "result.txt";
    ofstream clearFile(outputFile, ios::trunc);
    clearFile.close();
    string inputFiles[5] = {
        "input/FCFS_input.txt",
        "input/RR_input.txt",
        "input/SJF_input.txt",
        "input/SRTF_input.txt",
        "input/PRIORITY_input.txt"
    };
    for (int i = 0; i < 5; i++) {
        vector<Process> Process_vector;
        string current_algo = fin(inputFiles[i], Process_vector);

        if (current_algo == CPUalgorithm[0]) {
            FCFS(Process_vector);
        }
        else if (current_algo == CPUalgorithm[1]) {
            RR(Process_vector, 2);
        }
        else if (current_algo == CPUalgorithm[2]) {
            SJF(Process_vector);
        }
        else if (current_algo == CPUalgorithm[3]) {
            SRTF(Process_vector);
        }
        else if (current_algo == CPUalgorithm[4]) {
            PRIORITY(Process_vector);
        }
        calculate(Process_vector);
        saveResults(current_algo, Process_vector, outputFile);
        cout << "Processed: " << inputFiles[i] << " (" << current_algo << ")" << endl;
    }
    return 0;
}