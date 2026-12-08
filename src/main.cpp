#include "cli/menu.h"
#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    try {
        std::string conninfo;
        if (const char* env = std::getenv("DB_CONNINFO")) {
            conninfo = env;
        } else {
            const char* host = std::getenv("DB_HOST");
            const char* port = std::getenv("DB_PORT");
            const char* dbname = std::getenv("DB_NAME");
            const char* user = std::getenv("DB_USER");
            const char* password = std::getenv("DB_PASSWORD");

            if (!host || !dbname || !user || !password) {
                std::cerr << "Ошибка: не заданы параметры подключения к БД.\n";
                std::cerr << "Задайте DB_CONNINFO или DB_HOST/DB_NAME/DB_USER/DB_PASSWORD.\n";
                return 1;
            }
            conninfo = "host=" + std::string(host) +
                       " port=" + (port ? port : "5432") +
                       " dbname=" + std::string(dbname) +
                       " user=" + std::string(user) +
                       " password=" + std::string(password);
        }

        cli::Menu menu(conninfo);
        menu.run();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
