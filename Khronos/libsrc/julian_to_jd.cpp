#pragma once

/**	@file Julian_to_jd.cpp
	@author Garth Santor
	@date 2012-09-14

	Date and time library Julian conversion implementations.
	*/

#include <khronos/julian_calendar.hpp>

namespace khronos {

	jd_t julian_to_jd(year_t year, month_t month, day_t d) {
		long long a = (14 - month) / 12;
		long long y = year + 4800 - a;
		long long m = month + (12 * a) - 3;
		jd_t jdn = d + (153 * m + 2) / 5 + 365 * y + y / 4 - 32083.5;
		return jdn;
	}
	jd_t julian_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t min, second_t sec) {
		jd_t jdn = julian_to_jd(year, month, day);
		tod_t tod = khronos::tod(hour, min, sec);
		jd_t jd = jdn + tod;
		return jd;

	}


}
