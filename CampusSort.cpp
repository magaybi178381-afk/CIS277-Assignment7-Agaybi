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
