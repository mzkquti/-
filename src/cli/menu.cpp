#include "menu.h"
#include "../repository/author_repo.h"
#include "../repository/book_repo.h"
#include "../service/library_service.h"
#include <iostream>
#include <limits>
#include <string>

namespace cli {

Menu::Menu(const std::string& conninfo) : conninfo_(conninfo) {}

static int readInt(const std::string& prompt) {
    std::cout << prompt;
    int v;
    while (!(std::cin >> v)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Некорректный ввод. " << prompt;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return v;
}

static std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

void Menu::run() {
    AuthorRepository authorRepo(conninfo_);
    BookRepository bookRepo(conninfo_);
    LibraryService service(authorRepo, bookRepo);

    while (true) {
        std::cout << "\n=== Библиотека: учёт книг и авторов ===\n";
        std::cout << "1. Список авторов\n";
        std::cout << "2. Добавить автора\n";
        std::cout << "3. Обновить автора\n";
        std::cout << "4. Удалить автора\n";
        std::cout << "5. Список книг\n";
        std::cout << "6. Добавить книгу\n";
        std::cout << "7. Обновить книгу\n";
        std::cout << "8. Удалить книгу\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите пункт: ";

        int choice = readInt("");

        try {
            switch (choice) {
            case 1: {
                auto authors = service.listAuthors();
                std::cout << "\nАвторы:\n";
                for (const auto& a : authors) {
                    std::cout << "  ID: " << a.id << " | " << a.name
                              << " | Год рожд.: " << a.birth_year << "\n";
                }
                break;
            }
            case 2: {
                std::string name = readString("Имя автора: ");
                int year = readInt("Год рождения: ");
                service.addAuthor(name, year);
                std::cout << "Автор добавлен.\n";
                break;
            }
            case 3: {
                int id = readInt("ID автора: ");
                std::string name = readString("Новое имя: ");
                int year = readInt("Новый год рождения: ");
                service.updateAuthor(id, name, year);
                std::cout << "Автор обновлён.\n";
                break;
            }
            case 4: {
                int id = readInt("ID автора для удаления: ");
                service.removeAuthor(id);
                std::cout << "Автор удалён.\n";
                break;
            }
            case 5: {
                auto books = service.listBooks();
                std::cout << "\nКниги:\n";
                for (const auto& b : books) {
                    std::cout << "  ID: " << b.id << " | " << b.title
                              << " | Автор ID: " << b.author_id
                              << " | Год изд.: " << b.published_year << "\n";
                }
                break;
            }
            case 6: {
                std::string title = readString("Название книги: ");
                int authorId = readInt("ID автора: ");
                int year = readInt("Год издания: ");
                service.addBook(title, authorId, year);
                std::cout << "Книга добавлена.\n";
                break;
            }
            case 7: {
                int id = readInt("ID книги: ");
                std::string title = readString("Новое название: ");
                int authorId = readInt("ID автора: ");
                int year = readInt("Новый год издания: ");
                service.updateBook(id, title, authorId, year);
                std::cout << "Книга обновлена.\n";
                break;
            }
            case 8: {
                int id = readInt("ID книги для удаления: ");
                service.removeBook(id);
                std::cout << "Книга удалена.\n";
                break;
            }
            case 0:
                std::cout << "До свидания!\n";
                return;
            default:
                std::cout << "Неизвестный пункт.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }
}

} // namespace cli
