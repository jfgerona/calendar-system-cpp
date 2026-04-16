#pragma once
/**	@file Islamic.cpp
	@author Garth Santor
	@date 2013-09-20

	Islamic calendar class implementation.
	*/

#include <khronos/islamic_calendar.hpp>
#include <sstream>
namespace khronos {

	void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day) {
		jd = floor(jd) + 0.5;
		year = floor((30.0 * (jd - ISLAMIC_EPOCH) + 10646.0) / 10631.0);
		double j = ceil((jd - (29.0 + islamic_to_jd(year, 1.0, 1.0))) / 29.5) + 1.0;
		month = std::min(12.0, j);
		day = jd - islamic_to_jd(year, month, 1.0) + 1.0;
	}
	void jd_to_islamic(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second) {
		jd_to_islamic(jd, year, month, day);
		hms(jd, hour, minute, second);
	}




	std::string Islamic::to_string() const {
		std::ostringstream oss;

		// day of week
		oss << civil::islamic_day_name(day_of_week(to_jd())) << ", ";

		oss << islamic_month_name(month_i) << ' ' << (unsigned)day_i << ' ';

		std::string hstr;
		std::string mstr;
		std::string sstr;
		std::string ampm;
		bool amOrPm;

		//Formatting time
		//-------------------
		if (hour_i > 12) {
			hstr = std::to_string((hour_i - 12));
			amOrPm = true;
		}
		else if (hour_i == 12) {
			hstr = std::to_string(hour_i);
			amOrPm = true;
		}
		else if (hour_i == 0) {
			hstr = std::to_string((hour_i + 12));
			amOrPm = false;
		}
		else {
			hstr = std::to_string(hour_i);
			amOrPm = false;
		}

		if (minute_i < 10) {
			mstr = "0" + std::to_string(minute_i);
		}
		else {
			mstr = std::to_string(minute_i);
		}

		if (second_i < 10) {
			sstr = "0" + std::to_string((int)second_i);
		}
		else {
			sstr = std::to_string((int)second_i);
		}

		if (amOrPm == true) {
			ampm = "pm";
		}
		else {
			ampm = "am";
		}

		oss << year_i << ", " << hstr << ":" << mstr << ":" << sstr << " " << ampm;
		return oss.str();
	}

	/** islamic + (integer year) operator. */
	Islamic operator + (Islamic const& dt, detail::packaged_year_integer const& year) {
		year_t y = dt.year() + year.nYears_;
		month_t m = dt.month();
		day_t d = dt.day();
		hour_t h = dt.hour();
		minute_t mi = dt.minute();
		second_t s = dt.second();
		if (m == DhulHijja && d == 30 && !is_islamic_leapyear(y))
			d = 29;

		return Islamic(y, m, d, h, mi, s);
	}



	/** islamic + (integer month) operator. */
	Islamic operator + (Islamic const& dt, detail::packaged_month_integer const& month) {
		year_t yearsToAdd = month.nMonths_ / 12;
		month_t monthsToAdd = month.nMonths_ % 12;
		year_t y = dt.year() + yearsToAdd;
		month_t m = dt.month() + monthsToAdd;
		hour_t h = dt.hour();
		minute_t mi = dt.minute();
		second_t s = dt.second();
		int adjustment = (m - 1) / 12 + (m - 12) / 12;
		y += adjustment;
		m -= month_t(adjustment * 12);

		day_t d = std::min(dt.day(), islamic_days_in_month(m, is_islamic_leapyear(y)));

		return Islamic(y, m, d, h, mi, s);
	}
}