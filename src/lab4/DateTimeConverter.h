#pragma once
#include <cstdint>
#include <string>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <boost/date_time/gregorian/gregorian.hpp>

namespace NDateTime {
    uint64_t ToMilliseconds(const boost::posix_time::ptime& time);
    boost::posix_time::ptime FromMilliseconds(uint64_t ms);
    std::string ToIsoString(uint64_t ms);
    uint64_t FromIsoString(const std::string& isoStr);
    int CountWorkdays(const boost::gregorian::date& start, const boost::gregorian::date& end);
    uint64_t ToMillisecondsChrono(const boost::posix_time::ptime& time);
}