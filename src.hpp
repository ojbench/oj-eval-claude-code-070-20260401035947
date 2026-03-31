#ifndef _SJTU_CPP_FINAL_CPU_HPP_
#define _SJTU_CPP_FINAL_CPU_HPP_

#include <vector>
#include "task.hpp"

using namespace std;

typedef unsigned int uint;

namespace sjtu {
    // CPU base class, modifications is not allowed.
    class CPU {
    protected:
        CPUState state;
        vector<Task> tasks;

    public:
        CPU() : tasks() {
            state = idle;
        }

        // Add a new task.
        int addTask(const Task &t) {
            tasks.push_back(t);
            return 1;
        }

        // Change the priority of one process, return 1 if success and return 0 if fail.
        int changePriority(uint task_id, uint priority) {
            for (auto &task: tasks)
                if (task.task_id == task_id) {
                    task.priority = priority;
                    return 1;
                }
            return 0;
        }

        virtual pair<CPUState, uint> run() = 0;

        virtual ~CPU() = default;
    };

    // FCFS method based CPU.
    class CPU_FCFS : public CPU {
    public:
        pair<CPUState, uint> run() override {
            // Remove completed tasks (time == 0)
            for (auto it = tasks.begin(); it != tasks.end(); ) {
                if (it->time == 0) {
                    it = tasks.erase(it);
                } else {
                    ++it;
                }
            }

            // If no tasks, CPU is idle
            if (tasks.empty()) {
                state = idle;
                return make_pair(idle, 0);
            }

            // Execute the first task in the list (FCFS)
            state = busy;
            tasks[0].time--;
            return make_pair(busy, tasks[0].task_id);
        }
    };

    // SRTF method based CPU.
    class CPU_SRTF : public CPU {
    public:
        pair<CPUState, uint> run() override {
            // Remove completed tasks (time == 0)
            for (auto it = tasks.begin(); it != tasks.end(); ) {
                if (it->time == 0) {
                    it = tasks.erase(it);
                } else {
                    ++it;
                }
            }

            // If no tasks, CPU is idle
            if (tasks.empty()) {
                state = idle;
                return make_pair(idle, 0);
            }

            // Find task with shortest remaining time
            // If tie, use the one that was added first (earliest in the list)
            int min_idx = 0;
            for (int i = 1; i < tasks.size(); i++) {
                if (tasks[i].time < tasks[min_idx].time) {
                    min_idx = i;
                }
            }

            // Execute the task with shortest remaining time
            state = busy;
            tasks[min_idx].time--;
            return make_pair(busy, tasks[min_idx].task_id);
        }
    };

    // priority method based CPU.
    class CPU_PRIORITY : public CPU {
    public:
        pair<CPUState, uint> run() override {
            // Remove completed tasks (time == 0)
            for (auto it = tasks.begin(); it != tasks.end(); ) {
                if (it->time == 0) {
                    it = tasks.erase(it);
                } else {
                    ++it;
                }
            }

            // If no tasks, CPU is idle
            if (tasks.empty()) {
                state = idle;
                return make_pair(idle, 0);
            }

            // Find task with highest priority (lowest priority value)
            // If tie, use the one that was added first (earliest in the list)
            int min_idx = 0;
            for (int i = 1; i < tasks.size(); i++) {
                if (tasks[i].priority < tasks[min_idx].priority) {
                    min_idx = i;
                }
            }

            // Execute the task with highest priority
            state = busy;
            tasks[min_idx].time--;
            return make_pair(busy, tasks[min_idx].task_id);
        }
    };
}

#endif
