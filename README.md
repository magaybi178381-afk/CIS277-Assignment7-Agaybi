# CIS-277 Assignment 7: Campus Directory Sorting — Merge Sort or Heapsort

## Student
Name:Marc Agaybi

## Design
I chose **merge sort**. Records are compared by location (case-sensitive `std::string` order), then by numeric ID. One scratch vector is reused by every merge.

**Initial plan and prediction:** 

The merge sort structure is adapted from the handout example: it now sorts `RoomRecord` values by two keys, moves records, and returns early for fewer than two rooms.

## How to Compile
From the repository root:

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
```

## How to Run
```
./directory_demo
./student_tests
python validate.py
```

In PowerShell, use `.\directory_demo.exe` and `.\student_tests.exe`.

## Tests and Results
Compiled with GCC 13.3.0 on Linux with no warnings.

| Case | Expected and actual IDs | Result |
|---|---|---|
| Five-record example | 11, 24, 10, 31, 17 | Pass |
| Empty vector | none | Pass |
| One room | 5 | Pass |
| Already sorted | 1, 2, 3 | Pass |
| Reverse sorted | 1, 2, 3 | Pass |
| Empty name, ID 0, repeated names | 0, 7, 6, 8, 20, 100, 9 | Pass |

Public validator: all checks passed

## Analysis Questions
### 1. Trace one step
Left run: `24 Computer Lab, 31 Library`. Right run: `11 Cafeteria, 10 Library, 17 Tutoring`.

| Fronts compared | Taken | Merged IDs |
|---|---|---|
| 24 and 11 | 11 | 11 |
| 24 and 10 | 24 | 11, 24 |
| 31 and 10 | 10 (same name, smaller ID) | 11, 24, 10 |
| 31 and 17 | 31 | 11, 24, 10, 31 |
| Left run empty | 17 | 11, 24, 10, 31, 17 |

Both runs are sorted, so the smaller front is always the smallest record remaining.

### 2. Explain the tie
With location-only ordering, a stable sort keeps 31 before 10. Merge sort guarantees this because it takes the left record on a tie. The submitted program also compares IDs, so 10 comes before 31.

### 3. Account for the cost
The two recursive calls in `mergeRange` create about log2 n levels. The main merge loop makes fewer than n comparisons per level, so the worst case is O(n log n). The leftover loops make no comparisons. The scratch vector uses O(n) extra storage and the recursive stack uses O(log n), for O(n) total.

### 4. Connect to Assignment 6
A front desk often knows a room ID, and a hash table finds it in O(1) average time. Hash-bucket order is unrelated to names, so a visitor would have to search the whole list to browse by location.

## AI Use
I used Claude (Anthropic) to draft the code, tests and README. Claude checked them by compiling and running the tests, using sanitizers, and comparing 5,000 random inputs with std::sort.

What I learned: Merge sort splits a list in half until each part has one record or none, then merges the parts back in order. Because both runs are already sorted, only their front records need to be compared. When one run is used up, the rest of the other can be copied without more comparisons. Taking the left record on a tie keeps the sort stable. Merge sort takes O(n log n) time even in the worst case, but it needs O(n) extra space for the scratch vector.
