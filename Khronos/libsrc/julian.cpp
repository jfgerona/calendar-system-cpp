#pragma once

/**	@file Julian.cpp
	@author Garth Santor
	@date 2013-09-19

	Julian calendar class implementation.
	*/

#include <khronos/julian_calendar.hpp>
#include <sstream>

#include <cassert>
#include <ctime>
#include <iomanip>
#include <algorithm>

namespace khronos {

	void jd_to_julian(khronos::jd_t jd, khronos::year_t& year, khronos::month_t& month, khronos::day_t& day) {
		long long a = floor(jd + 0.5);
		long long b = a + 1524;
		long long c = floor((b - 122.1) / 365.25);
		long long d = floor(365.25 * c);
		long long e = floor((b - d) / 30.6001);
		month = (e < 14 ? floor(e - 1) : floor(e - 13));
		year = (month > 2 ? floor(c - 4716) : floor(c - 4715));
		day = b - d - floor(30.6001 * e);
	}

	void jd_to_julian(jd_t jd, year_t& y, month_t& m, day_t& d, hour_t& h, minute_t& mi, second_t& s) {
		jd_to_julian(jd, y, m, d);
		hms(jd, h, mi, s);
	}



	std::string Julian::to_string() const {
		std::ostringstream oss;

		// day of week
		oss << civil::day_name(day_of_week(to_jd())) << ", ";

		oss << julian_month_name(month_j) << ' ' << (unsigned)day_j << ' ';
		if (year_j <= 0)
			oss << (-year_j + 1) << " BC, ";
		else
			oss << year_j << " AD, ";
		std::string hstr;
		std::string mstr;
		std::string sstr;
		std::string ampm;
		bool amOrPm;

		//Formatting time
		//-------------------
		if (hour_j > 12) {
			hstr = std::to_string((hour_j - 12));
			amOrPm = true;
		}
		else if (hour_j == 12) {
			hstr = std::to_string(hour_j);
			amOrPm = true;
		}
		else if (hour_j == 0) {
			hstr = std::to_string((hour_j + 12));
			amOrPm = false;
		}
		else {
			hstr = std::to_string(hour_j);
			amOrPm = false;
		}

		if (minute_j < 10) {
			mstr = "0" + std::to_string(minute_j);
		}
		else {
			mstr = std::to_string(minute_j);
		}

		if (second_j < 10) {
			sstr = "0" + std::to_string((int)second_j);
		}
		else {
			sstr = std::to_string((int)second_j);
		}

		if (amOrPm == true) {
			ampm = "pm";
		}
		else {
			ampm = "am";
		}

		oss << hstr << ":" << mstr << ":" << sstr << " " << ampm;
		return oss.str();
	}


	/** Julian + (integer year) operator. */
	Julian operator + (Julian const& dt, detail::packaged_year_integer const& year) {
		year_t y = dt.year() + year.nYears_;
		month_t m = dt.month();
		day_t d = dt.day();

		if (m == February && d == 29 && !is_julian_leapyear(y))
			d = 28;

		return Julian(y, m, d);
	}



	/** Julian + (integer month) operator. */
	Julian operator + (Julian const& dt, detail::packaged_month_integer const& month) {
		year_t yearsToAdd = month.nMonths_ / 12;
		month_t monthsToAdd = month.nMonths_ % 12;
		year_t y = dt.year() + yearsToAdd;
		month_t m = dt.month() + monthsToAdd;

		int adjustment = (m - 1) / 12 + (m - 12) / 12;
		y += adjustment;
		m -= month_t(adjustment * 12);

		day_t d = std::min(dt.day(), julian_days_in_month(m, is_julian_leapyear(y)));

		return Julian(y, m, d);
	}
}