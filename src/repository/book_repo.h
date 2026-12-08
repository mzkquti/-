#pragma once
#include "../domain/book.h"
#include <string>
#include <vector>
#include <optional>

class BookRepository {
public:
    explicit BookRepository(const std::string& conninfo);
    ~BookRepository();

    std::vector<Book> findAll();
    std::optional<Book> findById(int id);
    void save(Book& book);
    void update(const Book& book);
    void remove(int id);

private:
    std::string conninfo_;
};
