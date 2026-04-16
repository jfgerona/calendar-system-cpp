#pragma once

#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <string>
#include <khronos/julian_day.hpp>
#include <khronos/gregorian_calendar.hpp>
/**	@file khronos/julian_calendar.hpp
	@author Garth Santor
	@date 2013-09-19

	Julian calendar functions and class declaration.
	*/

namespace khronos {



	//OPERATIONS
	constexpr bool is_julian_leapyear(year_t year) {
		return year % 4 == 0;
	}

	constexpr day_t julian_days_in_month(month_t month, bool isLeapYear) {
		return civil::days_in_month(month, isLeapYear);
	}

	constexpr char const* julian_month_name(month_t month) {
		return civil::month_name_long(month);
	}
	constexpr char const* julian_short_month_name(month_t month) {
		return civil::month_name_short(month);
	}

	//For converting julian to Jd date
	jd_t julian_to_jd(year_t year, month_t month, day_t day);
	jd_t julian_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);

	//jd to julian
	void jd_to_julian(jd_t jd, year_t& year, month_t& month, day_t& day);
	void jd_to_julian(jd_t jd, year_t& y, month_t& m, day_t& d, hour_t& h, minute_t& mi, second_t& s);

	//EPOCH
	double const JULIAN_EPOCH = 1721423.5;

	//CLASS

	class Julian {
		year_t		year_j = 1;
		month_t		month_j = 1;
		day_t		day_j = 1;
		second_t second_j = 0;
		minute_t minute_j = 0;
		hour_t hour_j = 0;

		void from_jd(jd_t jd) { jd_to_julian(jd, year_j, month_j, day_j); }
		jd_t to_jd() const { return julian_to_jd(year_j, month_j, day_j); }

	public:
		Julian() {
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
			t = gregorian_to_jd(localDateTime.year(), localDateTime.month(), localDateTime.day(), localDateTime.hour(), localDateTime.minute(), localDateTime.second());
			jd_to_julian(t, year_j, month_j, day_j);
		}

		constexpr Julian(year_t year, month_t month, day_t day) : year_j(year), month_j(month), day_j(day) {}
		constexpr Julian(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) : year_j(year), month_j(month), day_j(day), second_j(second), minute_j(minute), hour_j(hour) {}
		operator Jd() const { return Jd(to_jd()); }

		Julian(Jd const& jd) { from_jd(jd.jd()); }

		Julian& operator = (Jd const& jd) {
			from_jd(jd.jd());
			return *this;
		}

		std::string to_string() const;

		constexpr year_t  year() const { return year_j; }
		constexpr month_t month() const { return month_j; }
		constexpr day_t   day() const { return day_j; }
		constexpr hour_t hour() const { return hour_j; }
		constexpr minute_t minute() const { return minute_j; }
		constexpr second_t second() const { return second_j; }

	};
	// OPERATORS
	// ====================
	/** Julian + (integer month) */
	Julian operator + (Julian const& dt, detail::packaged_month_integer const& month);

	/** Julian - (integer month) */
	inline Julian operator - (Julian const& dt, detail::packaged_month_integer const& month) { return dt + detail::packaged_month_integer(-month.nMonths_); }

	/**	Julian + (integer year) */
	Julian operator + (Julian const& dt, detail::packaged_year_integer const& year);

	/**	Julian - (integer year) */
	inline Julian operator - (Julian const& dt, detail::packaged_year_integer const& year) { return dt + detail::packaged_year_integer(-year.nYears_); }

	/** Stream insertion operator. */
	inline std::ostream& operator << (std::ostream& os, Julian const& g) { return os << g.to_string(); }

} // end-of-namespace khronos
