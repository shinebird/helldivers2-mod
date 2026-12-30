#pragma once
#include <string>
#include <cstdint>

struct HashEntry {
    uint64_t    hash;
    std::string name;
    std::string nameZh;

    bool HasNameZh() const { return !nameZh.empty(); }
    const char* Name() const { return name.c_str(); }
    const char* NameZh() const { return nameZh.c_str(); }
};
