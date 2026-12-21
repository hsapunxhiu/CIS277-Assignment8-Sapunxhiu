## CIS277-Assignment8-Sapunxhiu

## Design
- Custom comparison & heap logic: Uses higherPriority and iterative siftDown with no <algorithm> heap functions or std::priority_queue.
- buildRoomHeap: Uses bottom-up heap construction starting at (n - 2) / 2 down to 0, avoiding unsigned underflow at 0. This runs in $O(n)$ comparisons and $O(1)$ extra space.
- takeBusiest: Moves the saved root out, promotes the last element, shrinks the vector with pop_back(), and sifts down iteratively. This runs in $O(\log n)$ comparisons and $O(1)$ extra space.

## Build and Run Commands
```text
g++ -std=c++23 main.cpp RoomDispatch.cpp -o dispatch
./dispatch
g++ -std=c++23 -I. tests/student_test.cpp RoomDispatch.cpp -o student_test
./student_test
python3 validate.py
```

## Built Tree and Trace

### Built Max-Heap (after buildRoomHeap)
Starting from the input counts [2, 5, 3, 9, 7, 6, 4], bottom-up siftDown runs at indices 2, 1, and 0:
- siftDown(2): swaps 3 with 6 → [2, 5, 6, 9, 7, 3, 4]
- siftDown(1): swaps 5 with 9 → [2, 9, 6, 5, 7, 3, 4]
- siftDown(0): swaps 2 with 9, then swaps 2 with 7 → [9, 7, 6, 5, 2, 3, 4]
The resulting max-heap tree:
```text
                [0] 9 (10 | Library)
              /                      \
     [1] 7 (11 | Cafeteria)     [2] 6 (52 | Media Center)
        /             \             /               \
 [3] 5 (31|Library) [4] 2 (24|CompLab) [5] 3 (17|Tutoring) [6] 4 (40|Advising)
 ```

### First Dispatch (takeBusiest) Trace
Immediately after removing 9 and promoting the last record (4):
[4, 7, 6, 5, 2, 3]

After repair swap 1 (at index 0, 4 swaps with higher-priority child 7 at index 1):
[7, 4, 6, 5, 2, 3]

After repair swap 2 (at index 1, 4 swaps with higher-priority child 5 at index 3):
[7, 5, 6, 4, 2, 3] (done—index 3 has no children)

Which room does the new root represent?
Room 11 — Cafeteria (7 open requests).

What happened to the removed record and why is it no longer in the vector?
The root record (10 | Library | 9) was moved into a local variable (busiest) to be returned as a std::optional<RoomLoad>. Its slot at index 0 was overwritten by the last active element (40 | Advising | 4), and heap.pop_back() shrank the vector's size from 7 to 6. It no longer appears in the vector so that the remaining elements form a valid 6-element max-heap for future dispatches.
 
## Test Results
```text
python3 validate.py
PASS empty
PASS one room, zero requests
PASS two rooms
PASS lecture example, stop after three
PASS lecture example, drain the heap
PASS ties by location and numeric ID
PASS left child only during repair
PASS already heap ordered, build only
PASS unsigned boundary values
9/9 checks passed

./student_test
42 | Advising | 9
15 | Computer Lab | 5
24 | Computer Lab | 5
10 | Library | 5
31 | Library | 5
PASS: Tied-count dispatch order matched expected output.
 ```

## AI Usage
Gemini was used to help improve my initial code for RoomDispatch.cpp. To verify the code, I double checked all required conditions for the loop to run properly, including that a while(true) loop checks if (index == 0) to break before decrementing, and that the base case (rooms.size() < 2) is present to prevent unsigned underflow and out-of-bounds memory access. Gemini also built the initial code structure for main.cpp and student_test. The program was verified with student_tests and validate.py.
