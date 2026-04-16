/**	@file Jdn.cpp
	@author Garth Santor
	@date 2012-09-16

	Date and time library to_string method implementations.
	*/


#include <khronos/julian_day.hpp>
#include <sstream>
#include <khronos/gregorian_calendar.hpp>
using namespace std;

/**	Jd default constructor.  Initialize to the current local time. */
namespace khronos {

	//Default constructor initilizes to now.
	Jd::Jd()
		: jd_(0) {


		time_t nowTime = time(NULL);
		struct tm tmNow;
		localtime_s(&tmNow, &nowTime);
		jd_ = gregorian_to_jd(
			year_t(tmNow.tm_year) + 1900,
			month_t(tmNow.tm_mon) + 1,
			day_t(tmNow.tm_mday),
			hour_t(tmNow.tm_hour), minute_t(tmNow.tm_min), second_t(tmNow.tm_sec)

		);
	}
	Jd::Jd(now_t now) {
		if (now == WTIMEOFDAY) {

			jdHMS();

		}
		else if (now == NOTIMEOFDAY) {
			time_t nowTime = time(NULL);
			struct tm tmNow;
			localtime_s(&tmNow, &nowTime);
			jd_ = gregorian_to_jd(
				year_t(tmNow.tm_year) + 1900,
				month_t(tmNow.tm_mon) + 1,
				day_t(tmNow.tm_mday)
			);
		}
	}
	void Jd::jdHMS() {

		time_t nowTime = time(NULL);
		struct tm tmNow;
		localtime_s(&tmNow, &nowTime);
		jd_ = gregorian_to_jd(
			year_t(tmNow.tm_year) + 1900,
			month_t(tmNow.tm_mon) + 1,
			day_t(tmNow.tm_mday),
			hour_t(tmNow.tm_hour), minute_t(tmNow.tm_min), second_t(tmNow.tm_sec)
		);

	}

	//Functions

	std::string Jd::to_string() const {
		std::ostringstream oss;
		oss << "JD " << jd_;
		return oss.str();
	}

}