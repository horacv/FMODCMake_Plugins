#include <doctest.h>

#include "tests_main.cpp"
#include "ans_dsp_common.hpp"

TEST_SUITE("DSP Common tests" * doctest::description("DSP common tests")) {
	TEST_CASE("Conversions: db to linear") {
		SUBCASE("Known anchors. (db -> lin)")
		{
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(-120), approx_relative(1e-6)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(-60), approx_relative(0.001)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(-20), approx_relative(0.1)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(-6.0206) , approx_relative(0.5)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(-3.0103), approx_relative(1 / std::sqrt(2))));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(0), approx_relative(1)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(3.0103), approx_relative(std::sqrt(2))));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(6.0206), approx_relative(2)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(20),approx_relative(10)));
			CHECK(doctest::detail::eq(ans_dsp::db_to_linear(40), approx_relative(100)));
		}
		SUBCASE("Roundtrip (db -> lin == lin -> db) - Sweep between -120 db to +24 db in steps of 0.5 dB")
		{
			float current = -120;
			float max = 24;
			while (current <= max)
			{
				CHECK(doctest::detail::eq(ans_dsp::linear_to_db(ans_dsp::db_to_linear(current)), approx_relative(current)));
				current += 0.5f;
			}
		}
		SUBCASE("Monotonicity Ascending (db -> lin). Sweep between -120 db to +24 db in steps of 0.5 dB."
		  "The next step must produce a value higher than the previous.")
		{
			float current = -120;
			float max = 24;
			while (current < max)
			{
				constexpr float increment = 0.5f;
				CHECK(doctest::detail::gt(ans_dsp::db_to_linear(current + increment), ans_dsp::db_to_linear(current)));
				current += increment;
			}
		}
		SUBCASE("Monotonicity Descending (db -> lin). Sweep between -120 db to +24 db in steps of 0.5 dB."
		  "The next step must produce a value lower than the previous.")
		{
			float current = 24;
			float min = -120;
			while (current > min)
			{
				constexpr float decrement = 0.5f;
				CHECK(doctest::detail::lt(ans_dsp::db_to_linear(current - decrement), ans_dsp::db_to_linear(current)));
				current -= decrement;
			}
		}
	}
	TEST_CASE("Conversions: linear to db") {
		SUBCASE("Known anchors. (lin -> db)")
		{
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(1e-6), approx_relative(-120)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(0.001), approx_relative(-60)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(0.1), approx_relative(-20)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(0.5), approx_relative(-6.0206)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(1 / std::sqrt(2)), approx_relative(-3.0103)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(1), approx_relative(0)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(std::sqrt(2)), approx_relative(3.0103)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(10), approx_relative(20)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(100), approx_relative(40)));
			CHECK(doctest::detail::eq(ans_dsp::linear_to_db(2), approx_relative(6.0206)));
		}
		SUBCASE("Roundtrip (lin -> db == db -> lin) - Sweep between 0.01 to 2 in steps of 0.01")
		{
			float current = 0.01f;
			float max = 2.f;
			while (current <= max)
			{
				CHECK(doctest::detail::eq(ans_dsp::db_to_linear(ans_dsp::linear_to_db(current)), approx_relative(current)));
				current += 0.01f;
			}
		}
		SUBCASE("Monotonicity Ascending (lin -> db). Sweep between 0.1 db to 100 in steps of 0.1."
		  "The next step must produce a value higher than the previous.")
		{
			float current = 0.1;
			float max = 100;
			while (current < max)
			{
				constexpr float increment = 0.1f;
				CHECK(doctest::detail::gt(ans_dsp::linear_to_db(current + increment), ans_dsp::linear_to_db(current)));
				current += increment;
			}
		}
		SUBCASE("Monotonicity Descending (lin -> db). Sweep between 100 to 0.1 in steps of 0.1."
		  "The next step must produce a value lower than the previous.")
		{
			float current = 100;
			float min = 0.1;
			while (current > min)
			{
				constexpr float decrement = 0.1f;
				CHECK(doctest::detail::lt(ans_dsp::linear_to_db(current - decrement), ans_dsp::linear_to_db(current)));
				current -= decrement;
			}
		}
	}
}