#define BOOST_TEST_MODULE Lab4Tests
#include <boost/test/unit_test.hpp>
#include "DateTimeConverter.h"
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/date_time/gregorian/gregorian.hpp>

// Тест 1: Эпоха (0 миллисекунд)
BOOST_AUTO_TEST_CASE(TestToMillisecondsEpoch) {
    boost::posix_time::ptime epoch(boost::gregorian::date(1970, 1, 1));
    BOOST_CHECK_EQUAL(NDateTime::ToMilliseconds(epoch), 0u);
}

// Тест 2: Обратное преобразование эпохи
BOOST_AUTO_TEST_CASE(TestFromMillisecondsEpoch) {
    auto time = NDateTime::FromMilliseconds(0);
    BOOST_CHECK_EQUAL(NDateTime::ToMilliseconds(time), 0u);
}

// Тест 3: Сравнение реализаций Boost и std::chrono
BOOST_AUTO_TEST_CASE(TestToMillisecondsChronoConsistency) {
    boost::posix_time::ptime time(boost::gregorian::date(2026, 11, 5), 
        boost::posix_time::hours(21) + boost::posix_time::minutes(36) + 
        boost::posix_time::seconds(47) + boost::posix_time::milliseconds(123));
    BOOST_CHECK_EQUAL(NDateTime::ToMilliseconds(time), NDateTime::ToMillisecondsChrono(time));
}

// Тест 4: Формирование строки ISO
BOOST_AUTO_TEST_CASE(TestToIsoString) {
    auto time = boost::posix_time::from_iso_extended_string("2026-11-05T21:36:47.123");
    uint64_t ms = NDateTime::ToMilliseconds(time);
    BOOST_CHECK_EQUAL(NDateTime::ToIsoString(ms), "2026-11-05T21:36:47.123Z");
}

// Тест 5: Круговое преобразование (туда-обратно)
BOOST_AUTO_TEST_CASE(TestRoundTripIso) {
    uint64_t ms = 1234567890123ULL; // Случайное число
    std::string iso = NDateTime::ToIsoString(ms);
    uint64_t back = NDateTime::FromIsoString(iso);
    BOOST_CHECK_EQUAL(back, ms);
}

// Тест 6: Некорректная строка должна вызывать исключение
BOOST_AUTO_TEST_CASE(TestInvalidIsoString) {
    BOOST_CHECK_THROW(NDateTime::FromIsoString("invalid"), std::invalid_argument);
}

// Тест 7: Дата до эпохи должна вызывать исключение
BOOST_AUTO_TEST_CASE(TestBeforeEpoch) {
    boost::posix_time::ptime time(boost::gregorian::date(1960, 1, 1));
    BOOST_CHECK_THROW(NDateTime::ToMilliseconds(time), std::invalid_argument);
}

// Тест 8: 29 февраля високосного года (2024)
BOOST_AUTO_TEST_CASE(TestLeapYearFeb29) {
    boost::posix_time::ptime leapDay(boost::gregorian::date(2024, 2, 29));
    uint64_t ms = NDateTime::ToMilliseconds(leapDay);
    auto back = NDateTime::FromMilliseconds(ms);
    BOOST_CHECK_EQUAL(back.date().day(), 29);
    BOOST_CHECK_EQUAL(back.date().month(), 2);
}

// Тест 9: Граница года (31 декабря 23:59:59.999)
BOOST_AUTO_TEST_CASE(TestYearBoundary) {
    boost::posix_time::ptime endOfYear(boost::gregorian::date(2025, 12, 31), 
        boost::posix_time::hours(23) + boost::posix_time::minutes(59) + 
        boost::posix_time::seconds(59) + boost::posix_time::milliseconds(999));
    uint64_t ms = NDateTime::ToMilliseconds(endOfYear);
    auto back = NDateTime::FromMilliseconds(ms);
    BOOST_CHECK_EQUAL(back.date().year(), 2025);
    BOOST_CHECK_EQUAL(back.time_of_day().total_milliseconds(), 86399999);
}

// Тест 10: Подсчет рабочих дней (Пн - Вс, 5 дней)
BOOST_AUTO_TEST_CASE(TestWorkdays) {
    boost::gregorian::date d1(2024, 1, 1); // Понедельник
    boost::gregorian::date d2(2024, 1, 7); // Воскресенье
    BOOST_CHECK_EQUAL(NDateTime::CountWorkdays(d1, d2), 5);
}

// Тест 11: Выходные дни (Сб - Сб, 0 дней)
BOOST_AUTO_TEST_CASE(TestWorkdaysSameDayWeekend) {
    boost::gregorian::date d1(2024, 1, 6); // Суббота
    boost::gregorian::date d2(2024, 1, 6); // Суббота
    BOOST_CHECK_EQUAL(NDateTime::CountWorkdays(d1, d2), 0);
}

// Тест 12: Перевернутые даты (конец раньше начала)
BOOST_AUTO_TEST_CASE(TestWorkdaysReverse) {
    boost::gregorian::date d1(2024, 1, 7);
    boost::gregorian::date d2(2024, 1, 1);
    BOOST_CHECK_EQUAL(NDateTime::CountWorkdays(d1, d2), 0);
}