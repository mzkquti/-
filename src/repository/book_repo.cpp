#include "book_repo.h"
#include <libpq-fe.h>
#include <stdexcept>

static std::string escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 2);
    for (char c : s) {
        if (c == '\'')
            out += "''";
        else
            out += c;
    }
    return out;
}

static PGconn* connectDb(const std::string& conninfo) {
    PGconn* conn = PQconnectdb(conninfo.c_str());
    if (PQstatus(conn) != CONNECTION_OK) {
        std::string err = PQerrorMessage(conn);
        PQfinish(conn);
        throw std::runtime_error("Ошибка подключения к БД: " + err);
    }
    return conn;
}

BookRepository::BookRepository(const std::string& conninfo)
    : conninfo_(conninfo) {}

BookRepository::~BookRepository() = default;

std::vector<Book> BookRepository::findAll() {
    PGconn* conn = connectDb(conninfo_);
    PGresult* res = PQexec(conn,
                           "SELECT id, title, author_id, published_year FROM books ORDER BY id;");
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка запроса: " + err);
    }

    std::vector<Book> result;
    int rows = PQntuples(res);
    for (int i = 0; i < rows; ++i) {
        Book b;
        b.id = std::stoi(PQgetvalue(res, i, 0));
        b.title = PQgetvalue(res, i, 1);
        b.author_id = std::stoi(PQgetvalue(res, i, 2));
        const char* py = PQgetvalue(res, i, 3);
        b.published_year = (py && py[0]) ? std::stoi(py) : 0;
        result.push_back(b);
    }

    PQclear(res);
    PQfinish(conn);
    return result;
}

std::optional<Book> BookRepository::findById(int id) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "SELECT id, title, author_id, published_year FROM books WHERE id = "
                        + std::to_string(id) + ";";
    PGresult* res = PQexec(conn, query.c_str());
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка запроса: " + err);
    }

    std::optional<Book> result;
    if (PQntuples(res) > 0) {
        Book b;
        b.id = std::stoi(PQgetvalue(res, 0, 0));
        b.title = PQgetvalue(res, 0, 1);
        b.author_id = std::stoi(PQgetvalue(res, 0, 2));
        const char* py = PQgetvalue(res, 0, 3);
        b.published_year = (py && py[0]) ? std::stoi(py) : 0;
        result = b;
    }

    PQclear(res);
    PQfinish(conn);
    return result;
}

void BookRepository::save(Book& book) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "INSERT INTO books (title, author_id, published_year) VALUES ('"
                        + escape(book.title) + "', "
                        + std::to_string(book.author_id) + ", "
                        + (book.published_year ? std::to_string(book.published_year) : "NULL")
                        + ") RETURNING id;";
    PGresult* res = PQexec(conn, query.c_str());
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка вставки: " + err);
    }

    book.id = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    PQfinish(conn);
}

void BookRepository::update(const Book& book) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "UPDATE books SET title = '"
                        + escape(book.title)
                        + "', author_id = " + std::to_string(book.author_id)
                        + ", published_year = "
                        + (book.published_year ? std::to_string(book.published_year) : "NULL")
                        + " WHERE id = " + std::to_string(book.id) + ";";
    PGresult* res = PQexec(conn, query.c_str());
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка обновления: " + err);
    }

    PQclear(res);
    PQfinish(conn);
}

void BookRepository::remove(int id) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "DELETE FROM books WHERE id = " + std::to_string(id) + ";";
    PGresult* res = PQexec(conn, query.c_str());
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка удаления: " + err);
    }

    PQclear(res);
    PQfinish(conn);
}
