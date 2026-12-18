#include "CampusSort.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

int passed = 0;
int failed = 0;

bool sameRecords(const std::vector<RoomRecord>& a, const std::vector<RoomRecord>& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i].id != b[i].id || a[i].location != b[i].location) return false;
    }
    return true;
}

void printList(const std::vector<RoomRecord>& rooms) {
    std::cout << '[';
    for (std::size_t i = 0; i < rooms.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << rooms[i].id << " \"" << rooms[i].location << '"';
    }
    std::cout << ']';
}

void check(const std::string& name,
           std::vector<RoomRecord> input,
           const std::vector<RoomRecord>& expected) {
    sortRooms(input);
    if (sameRecords(input, expected)) {
        ++passed;
        std::cout << "PASS  " << name << '\n';
    } else {
        ++failed;
        std::cout << "FAIL  " << name << "\n  expected: ";
        printList(expected);
        std::cout << "\n  actual:   ";
        printList(input);
        std::cout << '\n';
    }
}

}

int main() {
    check("assignment example",
          {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"},
           {10, "Library"}, {11, "Cafeteria"}},
          {{11, "Cafeteria"}, {24, "Computer Lab"}, {10, "Library"},
           {31, "Library"}, {17, "Tutoring"}});

    check("empty vector", {}, {});

    check("one room", {{42, "Gym"}}, {{42, "Gym"}});

    check("sorted input",
          {{3, "Atrium"}, {1, "Bookstore"}, {2, "Bookstore"}, {9, "Office"}},
          {{3, "Atrium"}, {1, "Bookstore"}, {2, "Bookstore"}, {9, "Office"}});

    check("reverse-sorted input",
          {{9, "Office"}, {2, "Bookstore"}, {1, "Bookstore"}, {3, "Atrium"}},
          {{3, "Atrium"}, {1, "Bookstore"}, {2, "Bookstore"}, {9, "Office"}});

    check("empty name, ID zero, case, repeats",
          {{5, "lab"}, {0, "Lab"}, {7, ""}, {0, ""}, {3, "Zoo"},
           {2, "Lab"}, {8, "Lab A"}},
          {{0, ""}, {7, ""}, {0, "Lab"}, {2, "Lab"}, {8, "Lab A"},
           {3, "Zoo"}, {5, "lab"}});

    check("all names equal",
          {{50, "Hall"}, {4, "Hall"}, {19, "Hall"}, {0, "Hall"}},
          {{0, "Hall"}, {4, "Hall"}, {19, "Hall"}, {50, "Hall"}});

    check("two rooms swapped",
          {{2, "B"}, {1, "A"}},
          {{1, "A"}, {2, "B"}});

    std::cout << '\n' << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}