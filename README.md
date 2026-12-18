# Assignment 7 — Campus Directory Sorting (Merge Sort)

## 1. Initial plan and prediction

**Algorithm:** Top-down merge sort, with one reusable scratch vector of n records.

**Comparing two records:** First compare `location` with `std::string`'s `<`, which is ascending and case-sensitive and uses the original strings with their spaces and capitalization. If the locations are equal, compare `id` numerically, smallest first. When both keys are equal, the merge takes the left record first (`<=`). Each record is copied as a whole, so an ID always stays with its name.

**Predicted order of IDs:** 11, 24, 10, 31, 17

| Input ID | Input location | Expected ID | Expected location |
|---|---|---|---|
| 24 | Computer Lab | 11 | Cafeteria |
| 31 | Library | 24 | Computer Lab |
| 17 | Tutoring | 10 | Library |
| 10 | Library | 31 | Library |
| 11 | Cafeteria | 17 | Tutoring |

"Cafeteria" comes before "Computer Lab" because 'a' < 'o' at the second character. The two Library records tie on name, so ID 10 goes before ID 31.

## 2. Build and run

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
./directory_demo
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
./student_tests
python validate.py
```
In PowerShell, use `.\directory_demo.exe` and `.\student_tests.exe`.

## 3. Results

### Demo output (`./directory_demo`)
```
Before sorting:
ID	Location
24	Computer Lab
31	Library
17	Tutoring
10	Library
11	Cafeteria

After sorting (merge sort, location then ID):
ID	Location
11	Cafeteria
24	Computer Lab
10	Library
31	Library
17	Tutoring
```
This matches my prediction.

### Student tests (`./student_tests`)

| Test | Expected | Actual |
|---|---|---|
| Assignment example | 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring | Same — PASS |
| Empty vector | [] | [] — PASS |
| One room | 42 Gym | 42 Gym — PASS |
| Sorted input | 3 Atrium, 1 Bookstore, 2 Bookstore, 9 Office | Same — PASS |
| Reverse-sorted input | 3 Atrium, 1 Bookstore, 2 Bookstore, 9 Office | Same — PASS |
| Empty name, ID 0, case, repeats | 0 "", 7 "", 0 Lab, 2 Lab, 8 "Lab A", 3 Zoo, 5 lab | Same — PASS |
| All names equal | 0, 4, 19, 50 (Hall) | Same — PASS |
| Two rooms swapped | 1 A, 2 B | Same — PASS |

Output: `8 passed, 0 failed`. The program exits with 0 when every test passes and 1 otherwise.

### Public validator (`python validate.py`)
```
PASS  empty
PASS  singleton
PASS  two out of order
PASS  campus directory
PASS  same location, numeric IDs
PASS  case, prefixes, and an empty location
PASS  already sorted
PASS  reverse sorted
```

## 4. Questions

### Trace one step (final merge of the example)
The top-level call splits the input at mid = 2. The two halves are sorted recursively into two runs:

- Left run: `[24 Computer Lab, 31 Library]`
- Right run: `[11 Cafeteria, 10 Library, 17 Tutoring]`

The merge compares the front record of each run:

1. 24 Computer Lab vs 11 Cafeteria: "Cafeteria" < "Computer Lab", so take **11 Cafeteria** (right).
2. 24 Computer Lab vs 10 Library: take **24 Computer Lab** (left).
3. 31 Library vs 10 Library: the names are equal and 10 < 31, so take **10 Library** (right).
4. 31 Library vs 17 Tutoring: take **31 Library** (left). The left run is now exhausted.
5. Leftover loop: `while (right < last)` copies the remaining **17 Tutoring**.

Merged run: `[11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring]`

This step keeps the ordering rule because both runs are already sorted. At each step, the smaller of the two front records is the smallest record left anywhere in either run, so the output is built in order. Once one run is empty, the other run's remaining records are already sorted and all at least as large as everything output so far, so copying them straight across is correct.

### Explain the tie
A stable sort keeps records with equal keys in their input order. If the comparison used location only and the input had 31 Library before 10 Library, a stable sort would guarantee 31 comes before 10.

My merge sort is stable. On a tie it takes the left record (`<=`), and the left run always holds records that came earlier in the input. So with a location-only comparison, it would output 31 then 10.

My submitted program uses two keys, so the two Library records never actually tie. The second key compares IDs and 10 < 31, which puts ID 10 first whatever order the records arrived in.

### Account for the cost
- **Comparisons:** The recursion halves the range each time, so there are ⌈log₂ n⌉ levels. Merging two runs with k records in total takes at most k − 1 comparisons (the `while (left < mid && right < last)` loop). Each level merges at most n records, so the worst case is under n⌈log₂ n⌉ record comparisons, which is **O(n log n)**. This bound holds for every input, including sorted and reverse-sorted ones. For n = 5 the worst case is 8 comparisons.
- **Extra storage:** One scratch vector of n records (`Rooms buffer(rooms.size())` in `sortRooms`), allocated once and reused by every merge. That makes it **O(n)**.
- **Recursive stack:** The two `mergeRange` calls nest to a depth of about ⌈log₂ n⌉ + 1, so the stack is **O(log n)**.

### Connect to Assignment 6
A hash table gives O(1) average lookup by room ID. That suits a front desk, where the staff already knows the exact ID and just needs that one record. But hash-bucket order depends on the hash function and table size, not on the names, so printing the table in bucket order gives a list that looks random. A visitor browsing by location wants an alphabetical list they can scan, with all the Library rooms next to each other. That's why the directory takes a snapshot and sorts it by location instead.

## 5. AI Use
I used Claude to help me understand instrcutions and help me when I was stuck.

**Verification:** I compiled with the exact assignment commands and got no warnings. I checked the demo output against my hand prediction. I ran the student tests (8/8 pass) and walked through the merge trace by hand. I also ran `validate.py`; see the results above.