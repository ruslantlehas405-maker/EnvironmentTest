#include <iostream>
#include <string>
#include <vector>
#include "DateTimeConverter.h"
#include <boost/program_options.hpp>

namespace po = boost::program_options;

int main(int argc, char* argv[]) {
    // Описываем все возможные аргументы командной строки
    po::options_description desc("Allowed options");
    desc.add_options()
        ("help,h", "produce help message")
        ("to-iso", po::value<uint64_t>(), "convert milliseconds to ISO string")
        ("from-iso", po::value<std::string>(), "convert ISO string to milliseconds")
        ("workdays", po::value<std::vector<std::string>>()->multitoken(), "count workdays between two dates (YYYY-MM-DD YYYY-MM-DD)");

    po::variables_map vm;
    try {
        // Парсим аргументы
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm);
    } catch (const po::error& e) {
        // Если аргументы неверные — выводим ошибку и возвращаем код 1
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr << desc << "\n";
        return 1;
    }

    // Если передан --help или нет аргументов вообще — показываем справку
    if (vm.count("help") || argc == 1) {
        std::cout << desc << "\n";
        return 0;
    }

    try {
        // Проверяем, какой аргумент был передан, и выполняем нужную функцию
        if (vm.count("to-iso")) {
            uint64_t ms = vm["to-iso"].as<uint64_t>();
            std::cout << NDateTime::ToIsoString(ms) << "\n";
        } 
        else if (vm.count("from-iso")) {
            std::string iso = vm["from-iso"].as<std::string>();
            std::cout << NDateTime::FromIsoString(iso) << "\n";
        }
        else if (vm.count("workdays")) {
            auto dates = vm["workdays"].as<std::vector<std::string>>();
            if (dates.size() != 2) {
                std::cerr << "Error: --workdays requires two dates\n";
                return 1;
            }
            // Преобразуем строки в даты Boost
            boost::gregorian::date d1 = boost::gregorian::from_string(dates[0]);
            boost::gregorian::date d2 = boost::gregorian::from_string(dates[1]);
            std::cout << NDateTime::CountWorkdays(d1, d2) << "\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}