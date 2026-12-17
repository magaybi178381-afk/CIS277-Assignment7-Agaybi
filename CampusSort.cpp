#include "CampusSort.h"

#include <utility>

namespace
{
using Size = std::vector<RoomRecord>::size_type;

bool comesBefore(const RoomRecord& a, const RoomRecord& b)
{
    if (a.location != b.location)
    {
        return a.location < b.location;
    }
    return a.id < b.id;
}

void mergeRange(std::vector<RoomRecord>& rooms,
                std::vector<RoomRecord>& buffer,
                Size first, Size last)
{
    if (last - first < 2)
    {
        return;
    }

    const Size mid = first + (last - first) / 2;
    mergeRange(rooms, buffer, first, mid);
    mergeRange(rooms, buffer, mid, last);

    Size left = first;
    Size right = mid;
    Size out = first;

    while (left < mid && right < last)
    {
        if (comesBefore(rooms[right], rooms[left]))
        {
            buffer[out++] = std::move(rooms[right++]);
        }
        else
        {
            buffer[out++] = std::move(rooms[left++]);
        }
    }

    while (left < mid)
    {
        buffer[out++] = std::move(rooms[left++]);
    }
    while (right < last)
    {
        buffer[out++] = std::move(rooms[right++]);
    }

    for (Size i = first; i < last; ++i)
    {
        rooms[i] = std::move(buffer[i]);
    }
}
}

void sortRooms(std::vector<RoomRecord>& rooms)
{
    if (rooms.size() < 2)
    {
        return;
    }

    std::vector<RoomRecord> buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}
