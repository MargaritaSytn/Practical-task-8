#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

struct Process {
    int id;
    int burst_time;
    int base_priority;
    int current_priority;
};

void simulateDynamicPriority(vector<Process>& processes, int quantum) {
    int time = 0;
    bool all_done = false;

    cout << "Початок планування з динамічним пріоритетом:\n";

    while (!all_done) {
        all_done = true;
        int highest_priority = -1;
        int selected_process_index = -1;

        for (size_t i = 0; i < processes.size(); ++i) {
            if (processes[i].burst_time > 0) {
                all_done = false;
                if (processes[i].current_priority > highest_priority) {
                    highest_priority = processes[i].current_priority;
                    selected_process_index = i;
                }
            }
        }

        if (all_done) break;

        Process& p = processes[selected_process_index];
        int time_spent = (p.burst_time < quantum) ? p.burst_time : quantum;

        cout << "Час [" << time << " - " << time + time_spent << "]: "
            << "Процес P" << p.id << " отримав процесор "
            << "Пріоритет до: " << p.current_priority << " ";

        p.burst_time -= time_spent;
        time += time_spent;

        cout << "Залишок часу: " << p.burst_time << endl;

        for (size_t i = 0; i < processes.size(); ++i) {
            if (processes[i].burst_time > 0) {
                if (i == selected_process_index) {
                    processes[i].current_priority = processes[i].base_priority;
                }
                else {
                    processes[i].current_priority++;
                }
            }
        }
    }
    cout << "Процеси завершено.\n";
}
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Process> processes = {
        {1, 5, 2, 2},
        {2, 3, 4, 4},
        {3, 4, 1, 1} 
    };

    int quantum = 2;

    cout << "Квант часу: " << quantum << endl;
    for (const auto& p : processes) {
        cout << "Процес P" << p.id << " - Час виконання: " << p.burst_time
            << ", Базовий пріоритет: " << p.base_priority << endl;
    }
    cout << endl;

    simulateDynamicPriority(processes, quantum);

    return 0;
}