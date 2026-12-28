#pragma once
#include <cstdint>

struct BookInfo {
    char author[64];
    char title[128];
    char publisher[64];
    std::int32_t year;
    std::int32_t pages;
};

static_assert(sizeof(BookInfo) == 264, "Unexpected book record size");
