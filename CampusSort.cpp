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
