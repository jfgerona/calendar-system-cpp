/*
khronos\gregorian_to_jdn.cpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'gregorian::to_jdn' implementation.
*/

#include <khronos/gregorian_calendar.hpp>

namespace khronos {
	/**	Real-number implementation. */
	jd_t greg2jd_real(year_t year, month_t month, day_t dayOfMonth) {
		long long y = year - 1;
		return
			GREGORIAN_EPOCH - 1
			+ 365 * y
			+ floor(y / 4.0)
			- floor(y / 100.0)
			+ floor(y / 400.0)
			+ floor(((367.0 * month - 362.0) / 12.0)
				+ ((month <= 2)
					? 0
					: (is_gregorian_leapyear(year) ? -1 : -2)))
			+ dayOfMonth;
	}

	jd_t gregorian_to_jd(year_t year, month_t month, day_t day) {
		assert(year > -4800 && "Minimum year is 4800 BCE");
		assert(month >= 1 && "Minimum month is January = 1");
		assert(month <= 12 && "Maximum month is December = 12");
		assert(day >= 1 && "Minimum day of the month is 1");
		assert(day <= 31 && "Maximum day of the month is 31");
		return greg2jd_real(year, month, day);

	}
	jd_t gregorian_to_jd(year_t year, month_t month, day_t day, hour_t hour, minute_t minute, second_t second) {

		jd_t jdn = gregorian_to_jd(year, month, day);
		tod_t tod = khronos::tod(hour, minute, second);
		jd_t jd = jdn + tod;
		return jd;
	}
};
