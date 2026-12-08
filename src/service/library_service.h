#pragma once
#include "../domain/author.h"
#include "../domain/book.h"
#include "../repository/author_repo.h"
#include "../repository/book_repo.h"
#include <vector>
#include <string>
#include <optional>

class LibraryService {
public:
    LibraryService(AuthorRepository& authorRepo, BookRepository& bookRepo);

    // Авторы
    std::vector<Author> listAuthors();
    void addAuthor(const std::string& name, int birthYear);
    void updateAuthor(int id, const std::string& name, int birthYear);
    void removeAuthor(int id);

    // Книги
    std::vector<Book> listBooks();
    void addBook(const std::string& title, int authorId, int publishedYear);
    void updateBook(int id, const std::string& title, int authorId, int publishedYear);
    void removeBook(int id);

    std::optional<Author> findAuthor(int id);
    std::optional<Book> findBook(int id);

private:
    AuthorRepository& authorRepo_;
    BookRepository& bookRepo_;
};
