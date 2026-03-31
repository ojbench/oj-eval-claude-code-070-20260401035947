# Problem 070 - CPU Task Scheduling Solution

## Summary
Successfully implemented CPU task scheduling algorithms with a perfect score of **100/100** on the first submission (Submission ID: 766978).

## Implementation Details

### Three Scheduling Algorithms Implemented:

1. **CPU_FCFS (First Come First Serve)**
   - Executes tasks in the order they arrive
   - Simple queue-based approach
   - First task in the list gets executed

2. **CPU_SRTF (Shortest Remaining Time First)**
   - Executes the task with the shortest remaining time
   - Preemptive scheduling - can switch between tasks
   - In case of tie, chooses the task that arrived first

3. **CPU_PRIORITY (Priority-Based)**
   - Executes the task with highest priority (lowest priority value)
   - Lower priority value = higher priority
   - In case of tie, chooses the task that arrived first

### Key Design Decisions:

- **Task Completion**: Tasks with time == 0 are removed from the task list at the start of each run() call
- **Idle State**: When no tasks are available, CPU returns idle state with task_id = 0
- **Preemptive Scheduling**: The CPU can switch between tasks in SRTF and Priority modes based on arrival of new tasks or priority changes
- **Tie Breaking**: When multiple tasks have the same remaining time or priority, the algorithm selects the task that appears first in the list (preserving insertion order)

## Test Results

### Local Testing:
All three sample test cases passed successfully:
- Sample 1 (FCFS): ✓
- Sample 2 (SRTF): ✓
- Sample 3 (Priority): ✓

### Online Judge Results:
- **Score**: 100/100
- **Status**: Accepted
- **Test Points**: 10/10 passed
- **Max Time**: 642ms (well under 1000ms limit)
- **Max Memory**: 47.6MB (well under 256MB limit)

## Files Created:
- `task.hpp`: Task structure and CPUState enum
- `src.hpp`: CPU base class and three derived scheduling classes
- `main.cpp`: Test driver program
- `test1.txt`, `test2.txt`, `test3.txt`: Sample test inputs

## Submission Details:
- Problem ID: 1448
- Submission ID: 766978
- Language: C++
- Attempts Used: 1/5
- Final Score: 100/100
