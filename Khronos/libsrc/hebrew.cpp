#pragma once
/**	@file Hebrew.cpp
	@author Garth Santor
	@date 2013-10-20
	Hebrew calendar class implementation.
	*/

#include <khronos/hebrew_calendar.hpp>
#include <sstream>

namespace khronos {

	std::string Hebrew::to_string() const {
		std::ostringstream oss;
		oss << hebrew_month_name(month_h) << ' ' << static_cast<unsigned>(day_h) << ' ';
		std::string hstr, mstr, sstr, ampm;
		bool amOrPm;

		if (hour_h > 12) {
			hstr = std::to_string((hour_h - 12));
			amOrPm = true;
		}
		else if (hour_h == 12) {
			hstr = std::to_string(hour_h);
			amOrPm = true;
		}
		else if (hour_h == 0) {
			hstr = std::to_string((hour_h + 12));
			amOrPm = false;
		}
		else {
			hstr = std::to_string(hour_h);
			amOrPm = false;
		}

		if (minute_h < 10) {
			mstr = "0" + std::to_string(minute_h);
		}
		else {
			mstr = std::to_string(minute_h);
		}

		if (second_h < 10) {
			sstr = "0" + std::to_string(static_cast<int>(second_h));
		}
		else {
			sstr = std::to_string(static_cast<int>(second_h));
		}

		ampm = amOrPm ? "pm" : "am";
		oss << year_h << ", " << hstr << ":" << mstr << ":" << sstr << " " << ampm;
		return oss.str();
	}

	Hebrew operator + (Hebrew const& dt, detail::packaged_year_integer const& year) {
		year_t y = dt.year() + year.nYears_;
		month_t m = dt.month();
		day_t d = dt.day();
		hour_t h = dt.hour();
		minute_t mi = dt.minute();
		second_t s = dt.second();
		if (m == Veadar && d == 30 && !is_hebrew_leapyear(y)) {
			d = 29;
		}
		return Hebrew(y, m, d, h, mi, s);
	}

	Hebrew operator + (Hebrew const& dt, detail::packaged_month_integer const& month) {
		year_t yearsToAdd = month.nMonths_ / 12;
		month_t monthsToAdd = month.nMonths_ % 12;
		year_t y = dt.year() + yearsToAdd;
		month_t m = dt.month() + monthsToAdd;
		hour_t h = dt.hour();
		minute_t mi = dt.minute();
		second_t s = dt.second();
		int adjustment = (m - 1) / 12 + (m - 12) / 12;
		y += adjustment;
		m -= static_cast<month_t>(adjustment * 12);

		day_t d = std::min(dt.day(), hebrew_days_in_month(y, m));
		return Hebrew(y, m, d, h, mi, s);
	}
}
