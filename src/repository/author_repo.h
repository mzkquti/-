#pragma once
#include "../domain/author.h"
#include <string>
#include <vector>
#include <optional>

class AuthorRepository {
public:
    explicit AuthorRepository(const std::string& conninfo);
    ~AuthorRepository();

    std::vector<Author> findAll();
    std::optional<Author> findById(int id);
    void save(Author& author);
    void update(const Author& author);
    void remove(int id);

private:
    std::string conninfo_;
};
