/*
 * Copyright (c) 2020 Arduino.  All rights reserved.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

/**************************************************************************************
 * INCLUDE
 **************************************************************************************/

#include <catch2/catch_test_macros.hpp>

#include <float.h>

#include <api/String.h>

#include "StringPrinter.h"

/**************************************************************************************
 * TEST CODE
 **************************************************************************************/

TEST_CASE ("Testing String::concat(const String &)", "[String-concat-01]")
{
  arduino::String str1("Hello "), str2("Arduino!");
  REQUIRE(str1.concat(str2) == 1);
  REQUIRE(str1 == "Hello Arduino!");
}

TEST_CASE ("Testing String::concat(const char *)", "[String-concat-02]")
{
  arduino::String str("Hello ");
  REQUIRE(str.concat("Arduino!") == 1);
  REQUIRE(str == "Hello Arduino!");
}

TEST_CASE ("Testing String::concat(char)", "[String-concat-03]")
{
  arduino::String str("Hello ");
  char const c = 'A';
  REQUIRE(str.concat(c) == 1);
  REQUIRE(str == "Hello A");
}

TEST_CASE ("Testing String::concat(unsigned char)", "[String-concat-04]")
{
  arduino::String str("Hello ");
  unsigned char const c = 'A';
  REQUIRE(str.concat(c) == 1);
  REQUIRE(str == "Hello 65"); /* ASCII['A'] = 65 */
}

TEST_CASE ("Testing String::concat(int)", "[String-concat-05]")
{
  arduino::String str("Hello ");
  int const num = -1;
  REQUIRE(str.concat(num) == 1);
  REQUIRE(str == "Hello -1");
}

TEST_CASE ("Testing String::concat(unsigned int)", "[String-concat-06]")
{
  arduino::String str("Hello ");
  unsigned int const num = 1;
  REQUIRE(str.concat(num) == 1);
  REQUIRE(str == "Hello 1");
}

TEST_CASE ("Testing String::concat(long)", "[String-concat-07]")
{
  arduino::String str("Hello ");
  long const num = -1;
  REQUIRE(str.concat(num) == 1);
  REQUIRE(str == "Hello -1");
}

TEST_CASE ("Testing String::concat(unsigned long)", "[String-concat-08]")
{
  arduino::String str("Hello ");
  unsigned long const num = 1;
  REQUIRE(str.concat(num) == 1);
  REQUIRE(str == "Hello 1");
}

TEST_CASE ("Testing String::concat(float)", "[String-concat-09]")
{
  arduino::String str("Hello ");
  float const num = 1.234f;
  REQUIRE(str.concat(num) == 1);
  REQUIRE(str == "Hello 1.23");
}

TEST_CASE ("Testing String::concat(double)", "[String-concat-10]")
{
  arduino::String str("Hello ");
  double const num = 5.678;
  REQUIRE(str.concat(num) == 1);
  REQUIRE(str == "Hello 5.68");
}

TEST_CASE ("Testing String::concat(const __FlashStringHelper *)", "[String-concat-11]")
{
#undef F
#define F(string_literal) (reinterpret_cast<const arduino::__FlashStringHelper *>(PSTR(string_literal)))
  arduino::String str1("Hello");
  REQUIRE(str1.concat(F(" Arduino")) == 1);
  REQUIRE(str1 == "Hello Arduino");
}

TEST_CASE ("Testing String::concat(float) with a large value", "[String-concat-12]")
{
  WHEN ("the integer part is longer than 20 characters") {
    /* 2^64 is exactly representable */
    arduino::String str("x");
    REQUIRE(str.concat(-18446744073709551616.0f) == 1);
    REQUIRE(str == "x-18446744073709551616.00");
  }
  WHEN ("the value is -FLT_MAX, the longest possible output") {
    arduino::String str;
    REQUIRE(str.concat(-FLT_MAX) == 1);
    REQUIRE(str.length() == 1 + (FLT_MAX_10_EXP + 1) + 3);
  }
}

TEST_CASE ("Testing String::concat(double) with a large value", "[String-concat-13]")
{
  WHEN ("the integer part is longer than 20 characters") {
    /* 10^22 is exactly representable */
    arduino::String str("x");
    REQUIRE(str.concat(1e22) == 1);
    REQUIRE(str == "x10000000000000000000000.00");
  }
  WHEN ("the value is -DBL_MAX, the longest possible output") {
    arduino::String str;
    REQUIRE(str.concat(-DBL_MAX) == 1);
    REQUIRE(str.length() == 1 + (DBL_MAX_10_EXP + 1) + 3);
  }
}
