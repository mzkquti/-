#pragma once
#include <string>

struct Book {
    int id = -1;
    std::string title;
    int author_id = -1;
    int published_year = 0;
};
