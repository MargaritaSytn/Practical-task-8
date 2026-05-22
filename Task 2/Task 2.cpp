#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <windows.h>

using namespace std;

struct Process {
    int id;
    int remaining_time;
};

void simulateMultilevelQueue(const vector<Process>& initial_processes) {
    queue<Process> q1, q2, q3, q4;

    for (const auto& p : initial_processes) {
        q1.push(p);
    }

    int t_q1 = 2;
    int t_q2 = 4;
    int t_q3 = 8;

    int current_time = 0;

    cout << "Початок симуляції багаторівневих черг\n";

    while (!q1.empty() || !q2.empty() || !q3.empty() || !q4.empty()) {
        if (!q1.empty()) {
            Process p = q1.front();
            q1.pop();
            int time_spent = min(p.remaining_time, t_q1);

            cout << "Час [" << current_time << " - " << current_time + time_spent
                << "]: Процес P" << p.id << " виконується у Q1. ";

            p.remaining_time -= time_spent;
            current_time += time_spent;

            if (p.remaining_time > 0) {
                q2.push(p);
                cout << "Залишок: " << p.remaining_time << " од. Переведено до Q2.\n";
            }
            else {
                cout << "Процес завершено.\n";
            }
        }
        else if (!q2.empty()) {
            Process p = q2.front();
            q2.pop();
            int time_spent = min(p.remaining_time, t_q2);

            cout << "Час [" << current_time << " - " << current_time + time_spent
                << "]: Процес P" << p.id << " виконується у Q2. ";

            p.remaining_time -= time_spent;
            current_time += time_spent;

            if (p.remaining_time > 0) {
                q3.push(p);
                cout << "Залишок: " << p.remaining_time << " од. Переведено до Q3.\n";
            }
            else {
                cout << "Процес завершено.\n";
            }
        }
        else if (!q3.empty()) {
            Process p = q3.front();
            q3.pop();
            int time_spent = min(p.remaining_time, t_q3);

            cout << "Час [" << current_time << " - " << current_time + time_spent
                << "]: Процес P" << p.id << " виконується у Q3. ";

            p.remaining_time -= time_spent;
            current_time += time_spent;

            if (p.remaining_time > 0) {
                q4.push(p); 
                cout << "Залишок: " << p.remaining_time << " од. Переведено до Q4.\n";
            }
            else {
                cout << "Процес завершено.\n";
            }
        }
        else if (!q4.empty()) {
            Process p = q4.front();
            q4.pop();
            int time_spent = p.remaining_time;

            cout << "Час [" << current_time << " - " << current_time + time_spent
                << "]: Процес P" << p.id << " виконується у Q4. ";

            p.remaining_time = 0;
            current_time += time_spent;

            cout << "Процес завершено остаточно.\n";
        }
    }
    cout << "Всі процеси завершено.\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<Process> processes = {
        {1, 15},
        {2, 5},
        {3, 1}
    };

    cout << "Параметри черг:\n";
    cout << "T(Q1) = 2, T(Q2) = 4, T(Q3) = 8, T(Q4) = Нескінченність\n\n";

    cout << "Вхідні процеси:\n";
    for (const auto& p : processes) {
        cout << "Процес P" << p.id << " потребує часу: " << p.remaining_time << endl;
    }
    cout << endl;

    simulateMultilevelQueue(processes);

    return 0;
}