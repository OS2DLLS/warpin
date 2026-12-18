#pragma once

#include <list>

// WarpIN uses list<T>(STORE) to construct an owning list.  std::list has the
// same iterator/push_back/erase semantics needed by WIArchive and WIArchiveRW.
template <typename T>
class list : public std::list<T>
{
    public:
        list() {}
        explicit list(int) {}
};
