#pragma once
/**	@file Islamic_to_jd.cpp
	@author Garth Santor
	@date 2013-09-19

	Islamic calendar conversion implementations.
	*/

#include <khronos/islamic_calendar.hpp>


namespace khronos {

	jd_t islamic_to_jd(year_t year, month_t month, day_t day) {
		return day + ceil(29.5 * (month - 1.0)) + (year - 1.0) * 354.0 + floor((3.0 + 11.0 * year) / 30.0) + ISLAMIC_EPOCH - 1.0;
	}

	jd_t islamic_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {
		jd_t jdn = islamic_to_jd(year, month, day);
		tod_t todValue = tod(hour, minute, second);
		if (todValue >= 0.5) {
			todValue -= 1;
		}
		jd_t jd = jdn + todValue;
		return jd;
	}


}