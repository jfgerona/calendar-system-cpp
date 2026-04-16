#pragma once
/**	@file Hebrew_to_jd.cpp
	@author Garth Santor
	@date 2012-09-14
	Hebrew calendar conversion implementations.
	*/

#include <khronos/hebrew_calendar.hpp>

namespace khronos {


	day_t delayOfWeek(year_t year) {
		month_t months = floor((235.0 * year - 234) / 19);
		month_t parts = 12084 + 13753 * months;
		day_t days = (months * 29 + floor(parts / 25920.0));
		if (3 * (days + 1) % 7 < 3) {
			days += 1;
		}
		return days;
	}

	day_t delayAdjacentYear(year_t year) {
		day_t last = delayOfWeek(year - 1);
		day_t present = delayOfWeek(year);
		day_t next = delayOfWeek(year + 1);
		day_t days = 0;
		if (next - present == 356) {
			days = 2;
		}
		else if (next - present != 356 && present - last == 382) {
			days = 1;
		}
		return days;
	}

	month_t monthsInYear(year_t year) {
		return is_hebrew_leapyear(year) ? 13 : 12;
	}

	day_t hebrew_days_in_year(year_t year) {
		return hebrew_to_jd(year + 1, 7, 1) - hebrew_to_jd(year, 7, 1);
	}


	jd_t hebrew_to_jd(year_t year, month_t month, day_t day) {
		jd_t jdn = HEBREW_EPOCH + delayOfWeek(year) + delayAdjacentYear(year) + day + 1;

		if (month < 7) {
			for (month_t m = 7; m <= monthsInYear(year); m++) {
				jdn += hebrew_days_in_month(year, m);
			}
			for (month_t m = 1; m <= month - 1; m++) {
				jdn += hebrew_days_in_month(year, m);
			}
		}
		else {
			for (month_t m = 7; m <= month - 1; m++) {
				jdn += hebrew_days_in_month(year, m);
			}
		}
		return jdn;
	}

	jd_t hebrew_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {
		jd_t jdn = hebrew_to_jd(year, month, day);
		tod_t todValue = tod(hour, minute, second);
		if (todValue >= 0.5) {
			todValue -= 1;
		}
		return jdn + todValue;
	}

	void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day) {
		jd = floor(jd) + 0.5;

		year_t count = static_cast<year_t>(floor(((jd - HEBREW_EPOCH) * 98496) / 35975351));
		year = count - 1;
		while (jd >= hebrew_to_jd(year + 1, 7, 1)) {
			year++;
		}

		if (jd < hebrew_to_jd(year, 1, 1)) {
			month = 7;
		}
		else {
			month = 1;
		}

		while (jd > hebrew_to_jd(year, month, hebrew_days_in_month(year, month))) {
			month++;
		}
		day = jd - hebrew_to_jd(year, month, 1) + 1;
	}

	void jd_to_hebrew(jd_t jd, year_t& year, month_t& month, day_t& day, hour_t& hour, minute_t& minute, second_t& second) {
		jd_to_hebrew(jd, year, month, day);
		hms(jd, hour, minute, second);
	}
}
