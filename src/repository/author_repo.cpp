#include "author_repo.h"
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

AuthorRepository::AuthorRepository(const std::string& conninfo)
    : conninfo_(conninfo) {}

AuthorRepository::~AuthorRepository() = default;

std::vector<Author> AuthorRepository::findAll() {
    PGconn* conn = connectDb(conninfo_);
    PGresult* res = PQexec(conn, "SELECT id, name, birth_year FROM authors ORDER BY id;");
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка запроса: " + err);
    }

    std::vector<Author> result;
    int rows = PQntuples(res);
    for (int i = 0; i < rows; ++i) {
        Author a;
        a.id = std::stoi(PQgetvalue(res, i, 0));
        a.name = PQgetvalue(res, i, 1);
        const char* by = PQgetvalue(res, i, 2);
        a.birth_year = (by && by[0]) ? std::stoi(by) : 0;
        result.push_back(a);
    }

    PQclear(res);
    PQfinish(conn);
    return result;
}

std::optional<Author> AuthorRepository::findById(int id) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "SELECT id, name, birth_year FROM authors WHERE id = "
                        + std::to_string(id) + ";";
    PGresult* res = PQexec(conn, query.c_str());
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка запроса: " + err);
    }

    std::optional<Author> result;
    if (PQntuples(res) > 0) {
        Author a;
        a.id = std::stoi(PQgetvalue(res, 0, 0));
        a.name = PQgetvalue(res, 0, 1);
        const char* by = PQgetvalue(res, 0, 2);
        a.birth_year = (by && by[0]) ? std::stoi(by) : 0;
        result = a;
    }

    PQclear(res);
    PQfinish(conn);
    return result;
}

void AuthorRepository::save(Author& author) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "INSERT INTO authors (name, birth_year) VALUES ('"
                        + escape(author.name) + "', "
                        + (author.birth_year ? std::to_string(author.birth_year) : "NULL")
                        + ") RETURNING id;";
    PGresult* res = PQexec(conn, query.c_str());
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::string err = PQerrorMessage(conn);
        PQclear(res);
        PQfinish(conn);
        throw std::runtime_error("Ошибка вставки: " + err);
    }

    author.id = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    PQfinish(conn);
}

void AuthorRepository::update(const Author& author) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "UPDATE authors SET name = '"
                        + escape(author.name)
                        + "', birth_year = "
                        + (author.birth_year ? std::to_string(author.birth_year) : "NULL")
                        + " WHERE id = " + std::to_string(author.id) + ";";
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

void AuthorRepository::remove(int id) {
    PGconn* conn = connectDb(conninfo_);
    std::string query = "DELETE FROM authors WHERE id = " + std::to_string(id) + ";";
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
