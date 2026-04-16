#include <khronos/vulcan_calendar.hpp>
#include <sstream>
#include <cmath>
#include <iostream> 

namespace khronos {

    jd_t vulcan_to_jd(year_t year, month_t month, day_t day) {

        if (year <= 0) year += 1;

        jd_t jd_value = VULCAN_EPOCH + (year - 1) * (12 * 21) + (month - 1) * 21 + (day - 1);

        return jd_value;
    }

    // Convert Vulcan date with time to Julian Day
    jd_t vulcan_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {
        if (year <= 0) year += 1;

        double fractional_day = (hour + minute / 60.0 + second / 3600.0) / 24.0;


        jd_t jd_value = vulcan_to_jd(year, month, day) + fractional_day;


        return jd_value;
    }


    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day) {

        jd_t days_since_epoch = jd - VULCAN_EPOCH;

        year = static_cast<year_t>(days_since_epoch / (12 * 21)) + 1;

        jd_t days_in_year = days_since_epoch - (year - 1) * (12 * 21);

        month = static_cast<month_t>(days_in_year / 21) + 1;
        day = static_cast<day_t>(days_in_year - (month - 1) * 21) + 1;

        if (year <= 0) year -= 1;

    }

    // Convert Julian Day to Vulcan date with time
    void jd_to_vulcan(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second) {

        jd_to_vulcan(jd, year, month, day);


        double day_fraction = jd - std::floor(jd);
        double total_seconds = day_fraction * 86400; 

        hour = static_cast<hour_t>(total_seconds / 3600);
        total_seconds -= hour * 3600;
        minute = static_cast<minute_t>(total_seconds / 60);
        second = static_cast<second_t>(total_seconds - minute * 60);

    }


    Vulcan::Vulcan() {
        time_t utcTime = time(NULL);
        struct tm localTime;
        localtime_s(&localTime, &utcTime);
        *this = Vulcan(
            localTime.tm_year + 1900,
            localTime.tm_mon + 1,
            localTime.tm_mday,
            localTime.tm_hour,
            localTime.tm_min,
            localTime.tm_sec
        );
    }

    Vulcan::Vulcan(year_t year, month_t month, day_t day)
        : year_(year), month_(month), day_(day), hour_(0), minute_(0), second_(0) {
    }

    Vulcan::Vulcan(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
        : year_(year), month_(month), day_(day), hour_(hour), minute_(minute), second_(second) {}

    Vulcan::Vulcan(Jd const& jd) {
        from_jd(jd.jd());
    }

    std::string Vulcan::to_string() const {
        std::ostringstream oss;
        oss << vulcan_month_name(month_) << " " << day_ << ", " << year_ << " ";
        oss << hour_ << ":"
            << std::setw(2) << std::setfill('0') << minute_ << ":"
            << std::setw(2) << std::setfill('0') << static_cast<int>(second_);

        return oss.str();
    }

    Vulcan operator+(Vulcan const& dt, detail::packaged_month_integer const& month) {
        year_t yearsToAdd = month.nMonths_ / 12;
        month_t monthsToAdd = month.nMonths_ % 12;
        year_t y = dt.year() + yearsToAdd;
        month_t m = dt.month() + monthsToAdd;

        int adjustment = (m - 1) / 12 + (m - 12) / 12;
        y += adjustment;
        m -= month_t(adjustment * 12);

        day_t d = std::min(dt.day(), vulcan_days_in_month(m, is_vulcan_leapyear(y)));
        return Vulcan(y, m, d, dt.hour(), dt.minute(), dt.second());
    }

    Vulcan operator+(Vulcan const& dt, detail::packaged_year_integer const& year) {
        year_t y = dt.year() + year.nYears_;
        return Vulcan(y, dt.month(), dt.day(), dt.hour(), dt.minute(), dt.second());
    }

    Vulcan operator-(Vulcan const& dt, detail::packaged_year_integer const& year) {
        return dt + detail::packaged_year_integer(-year.nYears_);
    }

    Vulcan operator-(Vulcan const& dt, detail::packaged_month_integer const& month) {
        return dt + detail::packaged_month_integer(-month.nMonths_);
    }

    Vulcan operator+(Vulcan const& dt, detail::packaged_day const& day) {
        jd_t jd = dt.to_jd();
        jd += day.nDays_;

        year_t newYear;
        month_t newMonth;
        day_t newDay;
        hour_t hour = dt.hour();
        minute_t minute = dt.minute();
        second_t second = dt.second();

        jd_to_vulcan(jd, newYear, newMonth, newDay, hour, minute, second);
        return Vulcan(newYear, newMonth, newDay, hour, minute, second);
    }

    Vulcan operator-(Vulcan const& dt, detail::packaged_day const& day) {
        jd_t jd = dt.to_jd();
        jd -= day.nDays_;

        year_t newYear;
        month_t newMonth;
        day_t newDay;
        hour_t hour = dt.hour();
        minute_t minute = dt.minute();
        second_t second = dt.second();

        jd_to_vulcan(jd, newYear, newMonth, newDay, hour, minute, second);

        return Vulcan(newYear, newMonth, newDay, hour, minute, second);
    }

    bool operator==(const Vulcan& lhs, const Vulcan& rhs) {
        return lhs.year() == rhs.year() &&
            lhs.month() == rhs.month() &&
            lhs.day() == rhs.day() &&
            lhs.hour() == rhs.hour() &&
            lhs.minute() == rhs.minute() &&
            lhs.second() == rhs.second();
    }

    bool operator!=(const Vulcan& lhs, const Vulcan& rhs) {
        return !(lhs == rhs);
    }

    std::ostream& operator<<(std::ostream& os, Vulcan const& v) {
        return os << v.to_string();
    }

}
