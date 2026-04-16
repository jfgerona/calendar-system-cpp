#pragma once
#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <khronos/gregorian_calendar.hpp>

/**	@file khronos/Islamic_calendar.hpp
	@author Garth Santor
	@date 2013-09-19

	Islamic calendar class and functions.
	*/
#pragma once
namespace khronos {
	double const ISLAMIC_EPOCH = 1948439.5;
	constexpr bool is_islamic_leapyear(year_t year) {
		return (11 * year + 14) % 30 < 11;
	}

	constexpr char const* islamic_month_name(month_t month) {
		return civil::islamic_month_name_long(month);
	}

	constexpr day_t islamic_days_in_month(month_t month, bool isLeapYear) {
		return civil::islamic_days_in_month(month, isLeapYear);
	}

	jd_t islamic_to_jd(year_t year, month_t month, day_t day);
	jd_t islamic_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);

	//jd to islamic
	void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day);
	void jd_to_islamic(jd_t jd, year_t& y, month_t& m, day_t& d, hour_t& h, minute_t& mi, second_t& s);


	class Islamic {
		year_t		year_i = 1;
		month_t		month_i = 1;
		day_t		day_i = 1;
		second_t second_i = 0;
		minute_t minute_i = 0;
		hour_t hour_i = 0;


		void from_jd(jd_t jd) { jd_to_islamic(jd, year_i, month_i, day_i, hour_i, minute_i, second_i); }
		jd_t to_jd() const { return islamic_to_jd(year_i, month_i, day_i, hour_i, minute_i, second_i); }

	public:
		Islamic() {
			time_t nowTime = time(NULL);
			struct tm tmNow;
			localtime_s(&tmNow, &nowTime);
			Gregorian localDateTime(
				year_t(tmNow.tm_year) + 1900,
				month_t(tmNow.tm_mon) + 1,
				day_t(tmNow.tm_mday),
				hour_t(tmNow.tm_hour),
				minute_t(tmNow.tm_min),
				second_t(tmNow.tm_sec)
			);
			jd_t t = 0;
			t = gregorian_to_jd(localDateTime.year(), localDateTime.month(), localDateTime.day());
			jd_to_islamic(t, year_i, month_i, day_i, hour_i, minute_i, second_i);
		}


		constexpr Islamic(year_t year, month_t month, day_t day) : year_i(year), month_i(month), day_i(day) {}
		constexpr Islamic(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) : year_i(year), month_i(month), day_i(day), second_i(second), minute_i(minute), hour_i(hour) {}
		operator Jd() const { return Jd(to_jd()); }

		Islamic(Jd const& jd) { from_jd(jd.jd()); }

		Islamic& operator = (Jd const& jd) {
			from_jd(jd.jd());
			return *this;
		}

		std::string to_string() const;

		constexpr year_t  year() const { return year_i; }
		constexpr month_t month() const { return month_i; }
		constexpr day_t   day() const { return day_i; }
		constexpr hour_t hour() const { return hour_i; }
		constexpr minute_t minute() const { return minute_i; }
		constexpr second_t second() const { return second_i; }

	};

	// OPERATORS
	// ====================
	/** Islamic + (integer month) */
	Islamic operator + (Islamic const& dt, detail::packaged_month_integer const& month);

	/** Islamic - (integer month) */
	inline Islamic operator - (Islamic const& dt, detail::packaged_month_integer const& month) { return dt + detail::packaged_month_integer(-month.nMonths_); }

	/**	Islamic + (integer year) */
	Islamic operator + (Islamic const& dt, detail::packaged_year_integer const& year);

	/**	Islamic - (integer year) */
	inline Islamic operator - (Islamic const& dt, detail::packaged_year_integer const& year) { return dt + detail::packaged_year_integer(-year.nYears_); }

	/** Stream insertion operator. */
	inline std::ostream& operator << (std::ostream& os, Islamic const& g) { return os << g.to_string(); }
}