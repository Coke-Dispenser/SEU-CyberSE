#include"CSA.h"
string fin(string path,vector<Process>&Process_vector)
{
	ifstream fin(path);
	string algorithm;
	getline(fin, algorithm);
	int process_num;
	fin >> process_num;
	for (int i = 0; i < process_num; i++)
	{
		char comma;
		Process process;
		fin >> process.pid >> comma >> process.arrival_time >> comma >> process.burst_time;
		process.remaining_time = process.burst_time;
		if (algorithm == CPUalgorithm[4])
		{
			fin >> process.priority;
		}
		else
			process.priority = 0;
		Process_vector.push_back(process);
	}
	return algorithm;
}
void FCFS(vector<Process>& Process_vector)
{
	queue<Process>Process_queue;
	int current_time = 0;
	int completed = 0;
	while (completed < Process_vector.size())
	{
		for (int i = 0; i < Process_vector.size(); i++)
		{
			if (Process_vector[i].arrival_time == current_time)
				Process_queue.push(Process_vector[i]);
		}
		if (!Process_queue.empty())
		{
			if (Process_queue.front().remaining_time == Process_queue.front().burst_time)
			{
				Process_queue.front().start_time = current_time;
			}
			Process_queue.front().remaining_time--;
			current_time++;
			if (Process_queue.front().remaining_time == 0)
			{
				Process_queue.front().finish_time = current_time;
				completed++;
				for (int i = 0; i < Process_vector.size(); i++)
				{
					if (Process_queue.front().pid == Process_vector[i].pid)
					{
						Process_vector[i] = Process_queue.front();
					}
				}
				Process_queue.pop();
			}
		}
		else
			current_time++;
	}
}
void RR(vector<Process>& Process_vector,int time_quantum)
{
	queue<Process>Process_queue;
	int current_time = 0;
	int completed = 0;
	int current_quantum = time_quantum;
	while (completed < Process_vector.size())
	{
		for (int i = 0; i < Process_vector.size(); i++)
		{
			if (Process_vector[i].arrival_time == current_time)
				Process_queue.push(Process_vector[i]);
		}
		if (!Process_queue.empty())
		{
			if (Process_queue.front().remaining_time == Process_queue.front().burst_time)
			{
				Process_queue.front().start_time = current_time;
			}
			current_quantum--;
			Process_queue.front().remaining_time--;
			current_time++;
			if (Process_queue.front().remaining_time == 0)
			{
				current_quantum = time_quantum;
				Process_queue.front().finish_time = current_time;
				completed++;
				for (int i = 0; i < Process_vector.size(); i++)
				{
					if (Process_queue.front().pid == Process_vector[i].pid)
					{
						Process_vector[i] = Process_queue.front();
					}
				}
				Process_queue.pop();
			}
			else if (current_quantum == 0&& Process_queue.front().remaining_time != 0)
			{
				current_quantum = time_quantum;
				Process_queue.push(Process_queue.front());
				Process_queue.pop();
			}
		}
		else
			current_time++;
	}
}
void SJF(vector<Process>& Process_vector)
{
	priority_queue<Process, vector<Process>, compareby_burst_time> Process_minHeap;
	int current_time = 0;
	int completed = 0;
	bool is_running = false;
	Process current_p;

	while (completed < Process_vector.size())
	{
		for (int i = 0; i < Process_vector.size(); i++)
		{
			if (Process_vector[i].arrival_time == current_time)
				Process_minHeap.push(Process_vector[i]);
		}

		if (!is_running && !Process_minHeap.empty())
		{
			current_p = Process_minHeap.top();
			Process_minHeap.pop();
			current_p.start_time = current_time;
			is_running = true;
		}

		if (is_running)
		{
			current_p.remaining_time--;
			current_time++;
			if (current_p.remaining_time == 0)
			{
				current_p.finish_time = current_time;
				completed++;
				for (int i = 0; i < Process_vector.size(); i++)
				{
					if (current_p.pid == Process_vector[i].pid)
						Process_vector[i] = current_p;
				}
				is_running = false;
			}
		}
		else
			current_time++;
	}
}
void SRTF(vector<Process>& Process_vector)
{
	priority_queue<Process, vector<Process>, compareby_remaining_time> Process_minHeap;
	int current_time = 0;
	int completed = 0;

	while (completed < Process_vector.size())
	{
		for (int i = 0; i < Process_vector.size(); i++)
		{
			if (Process_vector[i].arrival_time == current_time)
				Process_minHeap.push(Process_vector[i]);
		}

		if (!Process_minHeap.empty())
		{
			Process temp = Process_minHeap.top();
			Process_minHeap.pop();

			if (temp.remaining_time == temp.burst_time)
			{
				temp.start_time = current_time;
			}

			temp.remaining_time--;
			current_time++;

			if (temp.remaining_time == 0)
			{
				temp.finish_time = current_time;
				completed++;
				for (int i = 0; i < (int)Process_vector.size(); i++)
				{
					if (temp.pid == Process_vector[i].pid)
						Process_vector[i] = temp;
				}
			}
			else
			{
				Process_minHeap.push(temp);
			}
		}
		else
			current_time++;
	}
}
void PRIORITY(vector<Process>& Process_vector)
{
	priority_queue<Process, vector<Process>, compareby_priority> Process_minHeap;
	int current_time = 0;
	int completed = 0;

	while (completed <Process_vector.size())
	{
		for (int i = 0; i < Process_vector.size(); i++)
		{
			if (Process_vector[i].arrival_time == current_time)
				Process_minHeap.push(Process_vector[i]);
		}

		if (!Process_minHeap.empty())
		{
			Process temp = Process_minHeap.top();
			Process_minHeap.pop();

			if (temp.remaining_time == temp.burst_time)
			{
				temp.start_time = current_time;
			}

			temp.remaining_time--;
			current_time++;

			if (temp.remaining_time == 0)
			{
				temp.finish_time = current_time;
				completed++;
				for (int i = 0; i < Process_vector.size(); i++)
				{
					if (temp.pid == Process_vector[i].pid)
						Process_vector[i] = temp;
				}
			}
			else
			{
				Process_minHeap.push(temp);
			}
		}
		else
			current_time++;
	}
}
void calculate(vector<Process>& Process_vector)
{
	for (int i = 0; i < Process_vector.size(); i++)
	{
		Process_vector[i].turnround_time = Process_vector[i].finish_time - Process_vector[i].arrival_time;
		Process_vector[i].waiting_time = Process_vector[i].turnround_time - Process_vector[i].burst_time;
	}
}
void saveResults(string algorithm, const vector<Process>& Process_vector, string outputPath) {
	double total_turnaround = 0, total_waiting = 0, total_response = 0;
	int n = Process_vector.size();
	int max_finish_time = 0;
	int total_burst_time = 0;

	for (const auto& p : Process_vector) {
		total_turnaround += p.turnround_time;
		total_waiting += p.waiting_time;
		total_response += (p.start_time - p.arrival_time);
		total_burst_time += p.burst_time;
		if (p.finish_time > max_finish_time) max_finish_time = p.finish_time;
	}

	double avg_turnaround = total_turnaround / n;
	double avg_waiting = total_waiting / n;
	double avg_response = total_response / n;
	double throughput = (double)n / max_finish_time;
	double cpu_utilization = ((double)total_burst_time / max_finish_time) * 100.0;
	ofstream fout(outputPath, ios::app);
	fout << algorithm << " "
		<< fixed << setprecision(2)
		<< throughput << " "
		<< cpu_utilization << " "
		<< avg_turnaround << " "
		<< avg_response << " "
		<< avg_waiting << endl;
	fout.close();
}