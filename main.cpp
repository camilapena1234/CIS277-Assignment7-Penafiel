#include "CampusSort.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

void printRooms(const std::string& label, const std::vector<RoomRecord>& rooms) {
    std::cout << label << '\n';
    std::cout << "ID\tLocation\n";
    for (const RoomRecord& room : rooms) {
        std::cout << room.id << '\t' << room.location << '\n';
    }
    std::cout << '\n';
}

}

int main() {
    std::vector<RoomRecord> rooms{
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"},
    };

    printRooms("Before sorting:", rooms);
    sortRooms(rooms);
    printRooms("After sorting (merge sort, location then ID):", rooms);

    return 0;
}