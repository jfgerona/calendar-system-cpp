#pragma once
#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <string>
#include <array>
#include <sstream>
#include <iomanip>

namespace khronos {

    double const VULCAN_EPOCH = 173651.6;

    constexpr bool is_vulcan_leapyear(year_t year) {
        return (year % 4 == 0);
    }

    inline char const* vulcan_month_name(month_t month) {
        return civil::vulcan_month_name_long(month);
    }

    constexpr day_t vulcan_days_in_month(month_t month = 1, bool isLeapYear = false) {
        return civil::vulcan_days_in_month(month, isLeapYear);
    }

    jd_t vulcan_to_jd(year_t year, month_t month, day_t day);
    jd_t vulcan_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);

    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day);
    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second);

    class Vulcan {
        year_t year_;
        month_t month_;
        day_t day_;
        hour_t hour_;
        minute_t minute_;
        second_t second_;

    public:
        jd_t to_jd() const {
            return vulcan_to_jd(year_, month_, day_, hour_, minute_, second_);
        }

        void from_jd(jd_t jd) {
            jd_to_vulcan(jd, year_, month_, day_, hour_, minute_, second_);
        }

        Vulcan();
        Vulcan(year_t year, month_t month, day_t day);
        Vulcan(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);
        Vulcan(Jd const& jd);

        operator Jd() const { return Jd(to_jd()); }
        Vulcan& operator=(Jd const& jd) { from_jd(jd.jd()); return *this; }

        std::string to_string() const;

        year_t year() const { return year_; }
        month_t month() const { return month_; }
        day_t day() const { return day_; }
        hour_t hour() const { return hour_; }
        minute_t minute() const { return minute_; }
        second_t second() const { return second_; }
    };

    Vulcan operator+(Vulcan const& dt, detail::packaged_month_integer const& month);
    Vulcan operator-(Vulcan const& dt, detail::packaged_month_integer const& month);
    Vulcan operator+(Vulcan const& dt, detail::packaged_year_integer const& year);
    Vulcan operator-(Vulcan const& dt, detail::packaged_year_integer const& year);
    Vulcan operator+(Vulcan const& dt, detail::packaged_day const& day);
    Vulcan operator-(Vulcan const& dt, detail::packaged_day const& day);
    bool operator!=(const Vulcan& lhs, const Vulcan& rhs);
    bool operator==(const Vulcan& lhs, const Vulcan& rhs);
    std::ostream& operator<<(std::ostream& os, Vulcan const& v);

}
