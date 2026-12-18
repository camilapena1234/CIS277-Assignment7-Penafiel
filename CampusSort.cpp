#include "CampusSort.h"

#include <cstddef>

namespace {

using Size = std::size_t;
using Rooms = std::vector<RoomRecord>;

bool comesFirstOrTies(const RoomRecord& a, const RoomRecord& b) {
    if (a.location != b.location) {
        return a.location < b.location;
    }
    return a.id <= b.id;
}

void mergeRange(Rooms& rooms, Rooms& buffer, Size first, Size last) {
    if (last - first < 2) return;

    const Size mid = first + (last - first) / 2;
    mergeRange(rooms, buffer, first, mid);
    mergeRange(rooms, buffer, mid, last);

    Size left = first;
    Size right = mid;
    Size out = first;
    while (left < mid && right < last) {
        if (comesFirstOrTies(rooms[left], rooms[right])) {
            buffer[out++] = rooms[left++];
        } else {
            buffer[out++] = rooms[right++];
        }
    }

    while (left < mid) buffer[out++] = rooms[left++];
    while (right < last) buffer[out++] = rooms[right++];

    for (Size i = first; i < last; ++i) {
        rooms[i] = buffer[i];
    }
}

}

void sortRooms(std::vector<RoomRecord>& rooms) {
    if (rooms.size() < 2) return;
    Rooms buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}