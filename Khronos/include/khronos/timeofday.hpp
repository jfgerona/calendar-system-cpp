#pragma once

/*
khronos\timeofday.hpp
(c) Garth Santor
Created: 2015-09-22
Last Updated: 2015-09-22

Khronos library 'time-of-day' declarations.
*/
#include <assert.h>

namespace khronos {

	//converts 12 hour time stuff //PHASE 1
	constexpr hour_t operator ""_am(unsigned long long hour) {

		if (hour == 12) {
			hour = 0;
		}
		else if (hour > 12) {
			assert(hour > 12 && "am cannot be higher than 12am");
		}
		return (hour_t)hour;
	}
	constexpr hour_t operator  ""_pm(unsigned long long hour) {
		if (hour == 12) {
			hour = 0;
		}
		else if (hour > 12) {
			assert(hour > 12 && "cannot input higher than 12pm");
		}
		return (hour_t)hour + 12;
	}


	//concept time of day //PHASE 2

	constexpr tod_t tod(hour_t hour, minute_t min, second_t sec) {
		return (sec + 60 * (min + 60.0 * hour)) / (24.0 * 60 * 60);
	}


	//hours minutes and seconds from the julian time
	inline void hms(jd_t jd, hour_t& h, minute_t& m, second_t& s) {

		tod_t tod = (jd + 0.5) - (floor(jd + 0.5));
		double secondsInDay = floor(tod * 24 * 60 * 60 + 0.5);
		h = (hour_t)secondsInDay / (60 * 60);
		m = ((int)secondsInDay / 60) % 60;
		s = (int)secondsInDay % 60;

	}

}
