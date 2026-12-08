#include "library_service.h"
#include <stdexcept>

LibraryService::LibraryService(AuthorRepository& authorRepo,
                               BookRepository& bookRepo)
    : authorRepo_(authorRepo), bookRepo_(bookRepo) {}

std::vector<Author> LibraryService::listAuthors() {
    return authorRepo_.findAll();
}

void LibraryService::addAuthor(const std::string& name, int birthYear) {
    if (name.empty())
        throw std::invalid_argument("Имя автора не может быть пустым");
    Author a;
    a.name = name;
    a.birth_year = birthYear;
    authorRepo_.save(a);
}

void LibraryService::updateAuthor(int id, const std::string& name, int birthYear) {
    if (name.empty())
        throw std::invalid_argument("Имя автора не может быть пустым");
    auto opt = authorRepo_.findById(id);
    if (!opt)
        throw std::runtime_error("Автор не найден");
    Author a = *opt;
    a.name = name;
    a.birth_year = birthYear;
    authorRepo_.update(a);
}

void LibraryService::removeAuthor(int id) {
    auto opt = authorRepo_.findById(id);
    if (!opt)
        throw std::runtime_error("Автор не найден");
    authorRepo_.remove(id);
}

std::vector<Book> LibraryService::listBooks() {
    return bookRepo_.findAll();
}

void LibraryService::addBook(const std::string& title, int authorId,
                             int publishedYear) {
    if (title.empty())
        throw std::invalid_argument("Название книги не может быть пустым");
    if (!authorRepo_.findById(authorId))
        throw std::runtime_error("Автор с таким ID не найден");
    Book b;
    b.title = title;
    b.author_id = authorId;
    b.published_year = publishedYear;
    bookRepo_.save(b);
}

void LibraryService::updateBook(int id, const std::string& title,
                                int authorId, int publishedYear) {
    if (title.empty())
        throw std::invalid_argument("Название книги не может быть пустым");
    if (!bookRepo_.findById(id))
        throw std::runtime_error("Книга не найдена");
    if (!authorRepo_.findById(authorId))
        throw std::runtime_error("Автор с таким ID не найден");

    Book b = *bookRepo_.findById(id);
    b.title = title;
    b.author_id = authorId;
    b.published_year = publishedYear;
    bookRepo_.update(b);
}

void LibraryService::removeBook(int id) {
    if (!bookRepo_.findById(id))
        throw std::runtime_error("Книга не найдена");
    bookRepo_.remove(id);
}

std::optional<Author> LibraryService::findAuthor(int id) {
    return authorRepo_.findById(id);
}

std::optional<Book> LibraryService::findBook(int id) {
    return bookRepo_.findById(id);
}
