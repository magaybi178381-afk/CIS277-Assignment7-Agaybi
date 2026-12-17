#include "CampusSort.h"

#include <iostream>
#include <string>

namespace
{
int failures = 0;

std::string describe(const std::vector<RoomRecord>& rooms)
{
    std::string text = "[";
    for (const RoomRecord& room : rooms)
    {
        if (text.size() > 1)
        {
            text += ", ";
        }
        text += std::to_string(room.id) + " \"" + room.location + "\"";
    }
    return text + "]";
}

bool sameRecords(const std::vector<RoomRecord>& a,
                 const std::vector<RoomRecord>& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        if (a[i].id != b[i].id || a[i].location != b[i].location)
        {
            return false;
        }
    }
    return true;
}

void check(const std::string& name,
           std::vector<RoomRecord> input,
           const std::vector<RoomRecord>& expected)
{
    sortRooms(input);
    const bool passed = sameRecords(input, expected);
    if (!passed)
    {
        ++failures;
    }
    std::cout << (passed ? "PASS " : "FAIL ") << name
              << "\n  expected: " << describe(expected)
              << "\n  actual:   " << describe(input) << '\n';
}
}
