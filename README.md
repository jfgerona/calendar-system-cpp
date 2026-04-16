# Calendar System in C++

A C++ calendar and date-time project built for **INFO-3140 Object-Oriented Analysis and Modeling**. This project extends calendar functionality beyond basic Gregorian dates by supporting **time of day**, **Julian Day Number representation**, **date arithmetic**, and **calendar conversion logic** across multiple calendar systems.

## Overview

The goal of this project was to build a set of calendar classes that support both date and time operations while following object-oriented design principles. The system is centered around a `Jd` class for Julian Day Number calculations and calendar-specific classes that convert to and from that representation.

The project includes support for:

- Gregorian calendar
- Julian calendar
- Islamic calendar
- Hebrew calendar
- Vulcan calendar

It also includes logic for:

- comparing dates and times
- adding and subtracting time intervals
- handling leap years and month lengths
- converting between calendar systems
- formatting dates as readable strings
- passing provided Boost unit tests

## Features

- `Jd` class with Julian Day Number support
- Default constructors that initialize to the current date/time
- Literal constructor for direct Julian Day input
- Full set of relational operators:
  - `<=>`
  - `==`
  - `!=`
  - `<`
  - `<=`
  - `>`
  - `>=`
- Date/time arithmetic for:
  - seconds
  - minutes
  - hours
  - days
  - weeks
  - years
  - months
- Gregorian date formatting with 12-hour time output
- Conversion logic between `Jd` and multiple calendar systems
- Boost unit test compatibility

## Project Structure

The project is centered around several calendar-related classes:

### `Jd`
Represents time internally using a Julian Day Number, including the fractional part for time of day.

### `Gregorian`
Handles Gregorian dates with support for date/time construction, arithmetic, formatting, and conversion.

### `Julian`
Implements a Julian calendar class equivalent to the Gregorian class.

### `Islamic`
Implements Islamic calendar conversion algorithms and class behavior.

### `Hebrew`
Implements Hebrew calendar conversion algorithms and class behavior.

### `Vulcan`
Implements the Vulcan calendar conversion logic and class structure.

## Concepts Practiced

This project helped me practice and apply:

- object-oriented analysis and modeling
- class design in C++
- operator overloading
- date and time arithmetic
- calendar conversion algorithms
- handling edge cases like leap years and month-end rollover
- unit testing with Boost
- working within existing test-driven project requirements

## Example Capabilities

Examples of the kinds of operations this project supports:

- initialize a date/time object to the current moment
- create Gregorian dates with or without time
- add seconds, minutes, hours, days, weeks, months, or years
- compare two calendar objects using relational operators
- calculate the difference between dates
- convert between Julian Day representation and supported calendar systems
- format output as a readable string such as:

`Friday, September 27 2013 CE, 11:05:03 am`

## Technologies Used

- C++
- Visual Studio
- Boost Unit Test Framework

## Testing

This project was designed to pass the provided Boost unit tests. The assignment required implementing functionality in phases and enabling the test phases to be graded through the `ut_Khronos.hpp` file.

The project was developed to satisfy unit tests covering:

- Julian Day concepts
- Gregorian date/time behavior
- Islamic calendar concepts and conversion
- Hebrew calendar concepts and conversion
- Vulcan calendar conversion and class behavior

## What I Learned

One of the most valuable parts of this project was learning how to model time and date systems in a way that is both mathematically consistent and object-oriented. It also gave me hands-on experience dealing with tricky date edge cases, designing reusable classes, and implementing logic that had to satisfy strict unit tests.

## How to Run

1. Open the project in **Visual Studio**
2. Build the solution
3. Run the provided Boost unit tests
4. Enable or disable grading phases in `ut_Khronos.hpp` as needed

## Notes

- This project was created as part of a college assignment.
- The implementation was built around the assignment’s required unit tests.
- The focus was on correctness, calendar logic, and object-oriented design rather than UI.

## Why I Included This in My Portfolio

I included this project in my portfolio because it shows my ability to work on logic-heavy C++ programming tasks, implement class-based systems, handle edge cases carefully, and build code that meets formal testing requirements. It also demonstrates experience with date/time logic, algorithmic thinking, and test-driven development.
