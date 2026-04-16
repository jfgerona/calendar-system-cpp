#pragma once
#include <khronos/def.hpp>
#include <khronos/calendar.hpp>
#include <khronos/julian_day.hpp>
#include <khronos/gregorian_calendar.hpp>
/**	@file khronos/hebrew_calendar.hpp
	@author Garth Santor
	@date 2013-09-26
	Hebrew calendar class.
	*/

namespace khronos {

	double const HEBREW_EPOCH = 347995.5;

	constexpr bool is_hebrew_leapyear(year_t year) {
		return ((7 * year + 1) % 19) < 7;
	}


	constexpr char const* hebrew_month_name(month_t month) {
		return civil::hewbrew_month_name_long(month);
	}

	inline int hebrew_days_in_month(year_t year, month_t month) {
		static const int normal_month_days[] = { 30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29 };
		static const int leap_year_month_days[] = { 30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30 };

		if (is_hebrew_leapyear(year)) {
			return leap_year_month_days[month - 1];
		}
		else {
			return normal_month_days[month - 1];
		}
	}

	inline int hebrew_months_in_year(year_t year) {
		return is_hebrew_leapyear(year) ? 13 : 12;
	}


	jd_t hebrew_to_jd(year_t year, month_t month, day_t day);
	jd_t hebrew_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second);

	void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day);
	void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second);

	class Hebrew {
		year_t year_h = 1;
		month_t month_h = 1;
		day_t day_h = 1;
		hour_t hour_h = 0;
		minute_t minute_h = 0;
		second_t second_h = 0;

		void from_jd(jd_t jd) {
			jd_to_hebrew(jd, year_h, month_h, day_h, hour_h, minute_h, second_h);
		}

		jd_t to_jd() const {
			return hebrew_to_jd(year_h, month_h, day_h, hour_h, minute_h, second_h);
		}

	public:
		Hebrew() = default;
		constexpr Hebrew(year_t year, month_t month, day_t day) : year_h(year), month_h(month), day_h(day) {}
		constexpr Hebrew(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second)
			: year_h(year), month_h(month), day_h(day), hour_h(hour), minute_h(minute), second_h(second) {}

		operator Jd() const { return Jd(to_jd()); }

		Hebrew(Jd const& jd) { from_jd(jd.jd()); }

		Hebrew& operator = (Jd const& jd) {
			from_jd(jd.jd());
			return *this;
		}

		std::string to_string() const;

		constexpr year_t year() const { return year_h; }
		constexpr month_t month() const { return month_h; }
		constexpr day_t day() const { return day_h; }
		constexpr hour_t hour() const { return hour_h; }
		constexpr minute_t minute() const { return minute_h; }
		constexpr second_t second() const { return second_h; }
	};

	Hebrew operator + (Hebrew const& dt, detail::packaged_month_integer const& month);
	inline Hebrew operator - (Hebrew const& dt, detail::packaged_month_integer const& month) {
		return dt + detail::packaged_month_integer(-month.nMonths_);
	}

	Hebrew operator + (Hebrew const& dt, detail::packaged_year_integer const& year);
	inline Hebrew operator - (Hebrew const& dt, detail::packaged_year_integer const& year) {
		return dt + detail::packaged_year_integer(-year.nYears_);
	}

	inline std::ostream& operator << (std::ostream& os, Hebrew const& h) {
		return os << h.to_string();
	}
}
