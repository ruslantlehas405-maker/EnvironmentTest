#include "DateTimeConverter.h"
#include <stdexcept>
#include <chrono>
#include <sstream>
#include <iomanip> // Добавлено для ручного форматирования

namespace NDateTime {

// 1. Boost: ptime -> миллисекунды (с проверкой на дату до эпохи)
uint64_t ToMilliseconds(const boost::posix_time::ptime& time) {
    using namespace boost::posix_time;
    using namespace boost::gregorian;
    
    ptime epoch(date(1970, 1, 1)); // Точка отсчета
    if (time < epoch) {
        throw std::invalid_argument("Date before epoch"); // Задание: дата до эпохи вызывает ошибку
    }
    
    time_duration diff = time - epoch; // Разница во времени
    return static_cast<uint64_t>(diff.total_milliseconds());
}

// 2. Boost: миллисекунды -> ptime
boost::posix_time::ptime FromMilliseconds(uint64_t ms) {
    using namespace boost::posix_time;
    using namespace boost::gregorian;
    
    ptime epoch(date(1970, 1, 1));
    // ИСПРАВЛЕНИЕ 1: используем long long (64 бита), чтобы вместить большие числа
    return epoch + milliseconds(static_cast<long long>(ms));
}

// 3. Boost: ptime -> строка ISO (ручное форматирование для гарантии 3 знаков)
std::string ToIsoString(uint64_t ms) {
    auto time = FromMilliseconds(ms);
    
    // Получаем компоненты времени
    int year = time.date().year();
    int month = time.date().month();
    int day = time.date().day();
    int hour = time.time_of_day().hours();
    int min = time.time_of_day().minutes();
    int sec = time.time_of_day().seconds();
    int millis = time.time_of_day().fractional_seconds() / 1000; // Переводим микросекунды в миллисекунды

    // Собираем строку вручную
    std::ostringstream oss;
    oss << year << "-"
        << std::setw(2) << std::setfill('0') << month << "-"
        << std::setw(2) << std::setfill('0') << day << "T"
        << std::setw(2) << std::setfill('0') << hour << ":"
        << std::setw(2) << std::setfill('0') << min << ":"
        << std::setw(2) << std::setfill('0') << sec << "."
        << std::setw(3) << std::setfill('0') << millis << "Z";
        
    return oss.str();
}

// 4. Boost: строка ISO -> миллисекунды (с отловом ошибок)
uint64_t FromIsoString(const std::string& isoStr) {
    try {
        std::string clean = isoStr;
        // Если в конце есть 'Z', отрезаем её, чтобы Boost понял строку
        if (!clean.empty() && clean.back() == 'Z') clean.pop_back();
        
        // Парсим строку обратно в ptime
        auto time = boost::posix_time::from_iso_extended_string(clean);
        return ToMilliseconds(time);
    } catch (...) {
        // Задание: некорректная строка вызывает исключение
        throw std::invalid_argument("Invalid ISO string");
    }
}

// 5. Подсчет рабочих дней (используем day_iterator из Boost)
int CountWorkdays(const boost::gregorian::date& start, const boost::gregorian::date& end) {
    using namespace boost::gregorian;
    
    if (start > end) return 0; // Если дата начала позже конца, возвращаем 0
    
    int count = 0;
    // Идем по дням от start до end
    for (day_iterator it(start); it <= end; ++it) {
        // Проверяем, что день не воскресенье и не суббота
        if (it->day_of_week() != Sunday && it->day_of_week() != Saturday) {
            count++;
        }
    }
    return count;
}

// 6. std::chrono: Альтернативный способ перевода в миллисекунды
uint64_t ToMillisecondsChrono(const boost::posix_time::ptime& time) {
    using namespace boost::posix_time;
    using namespace boost::gregorian;
    
    ptime epoch(date(1970, 1, 1));
    if (time < epoch) throw std::invalid_argument("Date before epoch");
    
    time_duration diff = time - epoch;
    // Переводим в std::chrono::milliseconds и берем количество
    auto ms = std::chrono::milliseconds(diff.total_milliseconds());
    return static_cast<uint64_t>(ms.count());
}

}