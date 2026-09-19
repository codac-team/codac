/** 
 *  Codac tests
 * ----------------------------------------------------------------------------
 *  \date       2024
 *  \author     Simon Rohou
 *  \copyright  Copyright 2024 Codac Team
 *  \license    GNU Lesser General Public License (LGPL)
 */

#include <limits>
#include <catch2/catch_test_macros.hpp>
#include <codac2_Interval.h>
#include <codac2_IntervalVector.h>
#include <codac2_SlicedTube.h>
#include <codac2_Approx.h>

using namespace std;
using namespace codac2;

#include "codac2_tests_predefined_tubes.cpp"

// Run the same assertions with and without precomputed partial primitives.
template<typename T, typename F>
void check_integrals_in_both_modes(const SlicedTube<T>& x, F check)
{
  SECTION("Without precomputed primitives")
  {
    check([&](const auto&... t) { return x.integral(t...); },
          [&](const auto&... t) { return x.partial_integral(t...); });
  }

  SECTION("With precomputed primitives")
  {
    auto p = x.partial_primitives();
    check([&](const auto&... t) { return x.integral(t...,p); },
          [&](const auto&... t) { return x.partial_integral(t...,p); });
  }
}

TEST_CASE("Computing integration from 0, double argument")
{
  SECTION("Test tube1")
  {
    SlicedTube x = tube_test_1();
    x.set_ith_slice(Interval(-4,2), 14);

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(0)) == Interval(0));
      CHECK(Approx(integral(0.1)) == Interval(0.4,0.8));
      CHECK(Approx(integral(1.1)) == Interval(4.2,8.7));
      CHECK(Approx(integral(0.5)) == Interval(2,4));
      CHECK(Approx(integral(1.0)) == Interval(4,8));
      CHECK(Approx(integral(1.5)) == Interval(5,11.5));
      CHECK(Approx(integral(2.0)) == Interval(6,15));
      CHECK(Approx(integral(2.5)) == Interval(6.5,18));
      CHECK(Approx(integral(2.9),1e-8) == Interval(6.9,20.4));
      CHECK(Approx(integral(3.0)) == Interval(7,21));
      CHECK(Approx(integral(3.1),1e-8) == Interval(6.6,21.4));
      CHECK(Approx(integral(4.0),1e-8) == Interval(3,25));
    });
  }

  SECTION("Test tube1(01)")
  {
    SlicedTube x = tube_test_1_01();
    x.set_ith_slice(Interval(-4,2), 14);

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(0)) == Interval(0));
      CHECK(Approx(integral(0.1)) == Interval(0.4,0.8));
      CHECK(Approx(integral(1.1)) == Interval(4.2,8.7));
      CHECK(Approx(integral(0.5)) == Interval(2,4));
      CHECK(Approx(integral(1.0)) == Interval(4,8));
      CHECK(Approx(integral(1.5)) == Interval(5,11.5));
      CHECK(Approx(integral(2.0)) == Interval(6,15));
      CHECK(Approx(integral(2.5)) == Interval(6.5,18));
      CHECK(Approx(integral(2.9),1e-8) == Interval(6.9,20.4));
      CHECK(Approx(integral(3.0)) == Interval(7,21));
      CHECK(Approx(integral(3.1),1e-8) == Interval(6.6,21.4));
      CHECK(Approx(integral(4.0)) == Interval(3,25));
    });
  }

  SECTION("Test tube4")
  {
    SlicedTube x = tube_test4();
    x.set(Interval(-1,1), Interval(10,11));

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(0.0)) == Interval(0.0));
      CHECK(Approx(integral(0.1)) == Interval(0.1,0.2));
      CHECK(Approx(integral(0.9)) == Interval(0.9,1.8));
      CHECK(Approx(integral(1.0)) == Interval(1,2));
      CHECK(Approx(integral(1.2)) == Interval(1.2,2.4));
      CHECK(Approx(integral(2.0)) == Interval(2.0,4.0));
      CHECK(Approx(integral(3.0)) == Interval(3.0,6.0));
      CHECK(Approx(integral(5.0)) == Interval(5.0,10.0));
      CHECK(Approx(integral(7.0)) == Interval(7.0,14.0));
      CHECK(Approx(integral(9.0)) == Interval(9.0,18.0));
      CHECK(Approx(integral(10.0)) == Interval(9.5,19.5));
      CHECK(Approx(integral(10.1)) == Interval(9.4,19.6));
      CHECK(Approx(integral(11.0)) == Interval(8.5,20.5));
      CHECK(Approx(integral(11.5)) == Interval(7.75,20.25));
      CHECK(Approx(integral(12.5)) == Interval(6.5,20.5));
      CHECK(Approx(integral(12.6)) == Interval(6.4,20.6));
      CHECK(Approx(integral(14.5)) == Interval(7,23.5));
    });
  }
}

TEST_CASE("Computing integration from 0, interval argument")
{
  SECTION("Test tube1")
  {
    SlicedTube x = tube_test_1();
    x.set_ith_slice(Interval(-4,2), 14);

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(Interval(0))) == Interval(0));
      CHECK(Approx(integral(Interval(0.1))) == Interval(0.4,0.8));
      CHECK(Approx(integral(Interval(0.5))) == Interval(2,4));
      CHECK(Approx(integral(Interval(1.0))) == Interval(4,8));
      CHECK(Approx(integral(Interval(1.5))) == Interval(5,11.5));
      CHECK(Approx(integral(Interval(2.0))) == Interval(6,15));
      CHECK(Approx(integral(Interval(2.5))) == Interval(6.5,18));
      CHECK(Approx(integral(Interval(3.0))) == Interval(7,21));
      CHECK(Approx(integral(Interval(3.0))) == Interval(7,21));
      CHECK(Approx(integral(Interval(0.0,0.0))) == Interval(0,0));
      CHECK(Approx(integral(Interval(0.0,0.5))) == Interval(0,4));
      CHECK(Approx(integral(Interval(0.0,1.0))) == Interval(0,8));
      CHECK(Approx(integral(Interval(0.0,1.5))) == Interval(0,11.5));
      CHECK(Approx(integral(Interval(0.0,2.0))) == Interval(0,15));
      CHECK(Approx(integral(Interval(1.0,1.0))) == Interval(4,8));
      CHECK(Approx(integral(Interval(1.0,1.5))) == Interval(4,11.5));
      CHECK(Approx(integral(Interval(1.0,2.0))) == Interval(4,15));
      CHECK(Approx(integral(Interval(1.1,1.9))) == Interval(4.2,14.3));
      CHECK(Approx(integral(Interval(1.1,2.1)),1e-8) == Interval(4.2,15.6));
      CHECK(Approx(integral(Interval(6,7))) == Interval(-23,19));
      CHECK(Approx(integral(Interval(0,46)),1e-8) == Interval(-85,194));
    });
  }

  SECTION("Test tube1(01)")
  {
    SlicedTube x = tube_test_1_01();

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(Interval(0))) == Interval(0));
      CHECK(Approx(integral(Interval(0.1))) == Interval(0.4,0.8));
      CHECK(Approx(integral(Interval(0.5))) == Interval(2,4));
      CHECK(Approx(integral(Interval(1.0))) == Interval(4,8));
      CHECK(Approx(integral(Interval(1.5))) == Interval(5,11.5));
      CHECK(Approx(integral(Interval(2.0))) == Interval(6,15));
      CHECK(Approx(integral(Interval(2.5))) == Interval(6.5,18));
      CHECK(Approx(integral(Interval(3.0))) == Interval(7,21));
      CHECK(Approx(integral(Interval(3.0))) == Interval(7,21));
      CHECK(Approx(integral(Interval(0.0,0.0))) == Interval(0,0));
      CHECK(Approx(integral(Interval(0.0,0.5))) == Interval(0,4));
      CHECK(Approx(integral(Interval(0.0,1.0))) == Interval(0,8));
      CHECK(Approx(integral(Interval(0.0,1.5))) == Interval(0,11.5));
      CHECK(Approx(integral(Interval(0.0,2.0))) == Interval(0,15));
      CHECK(Approx(integral(Interval(1.0,1.0))) == Interval(4,8));
      CHECK(Approx(integral(Interval(1.0,1.5))) == Interval(4,11.5));
      CHECK(Approx(integral(Interval(1.0,2.0))) == Interval(4,15));
      CHECK(Approx(integral(Interval(1.1,1.9))) == Interval(4.2,14.3));
      CHECK(Approx(integral(Interval(1.1,2.1)),1e-8) == Interval(4.2,15.6));
      CHECK(Approx(integral(Interval(6,7))) == Interval(-23,19));
      CHECK(x.tdomain()->t0_tf() == Interval(0,46));
      CHECK(x.codomain() == Interval(-11,13));
      CHECK(Approx(integral(Interval(0,46))) == Interval(-85,194));
    });
  }

  SECTION("Test tube4")
  {
    SlicedTube x = tube_test4();
    x.set(Interval(-1,1), Interval(10,11));

    check_integrals_in_both_modes(x,[&](auto integral, auto partial_integral)
    {
      CHECK(Approx(integral(Interval(12.5))) == Interval(6.5,20.5));
      CHECK(Approx(integral(Interval(14.5))) == Interval(7,23.5));
      auto p_intv = partial_integral(Interval(12.5,14.5));
      CHECK(Approx(p_intv.first) == Interval(6.,7.));
      CHECK(Approx(p_intv.second) == Interval(20.5,23.5));
      CHECK(Approx(integral(Interval(12.5,14.5))) == Interval(6.0,23.5));
      CHECK(Approx(integral(Interval(0))) == Interval(0));
      CHECK(Approx(integral(Interval(10.2))) == Interval(9.3,19.7));
      CHECK(Approx(integral(Interval(1.5,3.5))) == Interval(1.5,7));
      CHECK(Approx(integral(Interval(9,21))) == Interval(6,36.5));
    });
  }

  SECTION("Test tube4(05)")
  {
    SlicedTube x = tube_test4_05();
    x.set(Interval(-1,1), Interval(10,11));

    check_integrals_in_both_modes(x,[&](auto integral, auto partial_integral)
    {
      CHECK(Approx(integral(Interval(12.5))) == Interval(6.5,20.5));
      CHECK(Approx(integral(Interval(14.5))) == Interval(7,23.5));
      auto p_intv = partial_integral(Interval(12.5,14.5));
      CHECK(Approx(p_intv.first) == Interval(6.,7.));
      CHECK(Approx(p_intv.second) == Interval(20.5,23.5));
      CHECK(Approx(integral(Interval(12.5,14.5))) == Interval(6.0,23.5));
      CHECK(Approx(integral(Interval(0))) == Interval(0));
      CHECK(Approx(integral(Interval(10.2))) == Interval(9.3,19.7));
      CHECK(Approx(integral(Interval(1.5,3.5))) == Interval(1.5,7));
      CHECK(Approx(integral(Interval(9,21))) == Interval(6,36.5));
    });
  }
}

TEST_CASE("Computing integration from 0, partial integration")
{
  SECTION("Test tube4")
  {
    SlicedTube x = tube_test4();
    x.set(Interval(-1,1), Interval(10,11));

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0))) == make_pair(Interval(0.), Interval(0.)));
      CHECK(Approx(partial_integral(Interval(0.2))) == make_pair(Interval(0.2), Interval(0.4)));
      CHECK(Approx(partial_integral(Interval(0.1))) == make_pair(Interval(0.1), Interval(0.2)));
      CHECK(Approx(partial_integral(Interval(0.9))) == make_pair(Interval(0.9), Interval(1.8)));
      CHECK(Approx(partial_integral(Interval(1.0))) == make_pair(Interval(1), Interval(2)));
      CHECK(Approx(partial_integral(Interval(1.2))) == make_pair(Interval(1.2), Interval(2.4)));
      CHECK(Approx(partial_integral(Interval(2.0))) == make_pair(Interval(2.0), Interval(4.0)));
      CHECK(Approx(partial_integral(Interval(3.0))) == make_pair(Interval(3.0), Interval(6.0)));
      CHECK(Approx(partial_integral(Interval(5.0))) == make_pair(Interval(5.0), Interval(10.0)));
      CHECK(Approx(partial_integral(Interval(7.0))) == make_pair(Interval(7.0), Interval(14.0)));
      CHECK(Approx(partial_integral(Interval(9.0))) == make_pair(Interval(9.0), Interval(18.0)));
      CHECK(Approx(partial_integral(Interval(10.0))) == make_pair(Interval(9.5), Interval(19.5)));
      CHECK(Approx(partial_integral(Interval(10.1)),1e-8) == make_pair(Interval(9.4), Interval(19.6)));
      CHECK(Approx(partial_integral(Interval(11.0))) == make_pair(Interval(8.5), Interval(20.5)));
      CHECK(Approx(partial_integral(Interval(12.5))) == make_pair(Interval(6.5), Interval(20.5)));
      CHECK(Approx(partial_integral(Interval(12.6)),1e-8) == make_pair(Interval(6.4), Interval(20.6)));
      CHECK(Approx(partial_integral(Interval(14.5))) == make_pair(Interval(7), Interval(23.5)));
      CHECK(Approx(partial_integral(Interval(12.5,13))) == make_pair(Interval(6,6.5), Interval(20.5,21)));
      CHECK(Approx(partial_integral(Interval(13,14))) == make_pair(Interval(6,6.5), Interval(21,22.5)));
      CHECK(Approx(partial_integral(Interval(14,14.5))) == make_pair(Interval(6.5,7), Interval(22.5,23.5)));
      CHECK(Approx(partial_integral(Interval(12.5,14.5))) == make_pair(Interval(6.0,7.0), Interval(20.5,23.5)));
      CHECK(Approx(partial_integral(Interval(1.5,3.5))) == make_pair(Interval(1.5,3.5), Interval(3,7)));
      CHECK(Approx(partial_integral(Interval(9,21))) == make_pair(Interval(6,13.5), Interval(18,36.5)));
    });
  }

  SECTION("Test tube4(05)")
  {
    SlicedTube x = tube_test4_05();

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0))) == make_pair(Interval(0.), Interval(0.)));
      CHECK(Approx(partial_integral(Interval(0.2))) == make_pair(Interval(0.2), Interval(0.4)));
      CHECK(Approx(partial_integral(Interval(0.1))) == make_pair(Interval(0.1), Interval(0.2)));
      CHECK(Approx(partial_integral(Interval(0.9))) == make_pair(Interval(0.9), Interval(1.8)));
      CHECK(Approx(partial_integral(Interval(1.0))) == make_pair(Interval(1), Interval(2)));
      CHECK(Approx(partial_integral(Interval(1.2))) == make_pair(Interval(1.2), Interval(2.4)));
      CHECK(Approx(partial_integral(Interval(2.0))) == make_pair(Interval(2.0), Interval(4.0)));
      CHECK(Approx(partial_integral(Interval(3.0))) == make_pair(Interval(3.0), Interval(6.0)));
      CHECK(Approx(partial_integral(Interval(5.0))) == make_pair(Interval(5.0), Interval(10.0)));
      CHECK(Approx(partial_integral(Interval(7.0))) == make_pair(Interval(7.0), Interval(14.0)));
      CHECK(Approx(partial_integral(Interval(9.0))) == make_pair(Interval(9.0), Interval(18.0)));
      CHECK(Approx(partial_integral(Interval(10.0))) == make_pair(Interval(9.5), Interval(19.5)));
      CHECK(Approx(partial_integral(Interval(10.1)),1e-8) == make_pair(Interval(9.4), Interval(19.6)));
      CHECK(Approx(partial_integral(Interval(11.0))) == make_pair(Interval(8.5), Interval(20.5)));
      CHECK(Approx(partial_integral(Interval(12.5))) == make_pair(Interval(6.5), Interval(20.5)));
      CHECK(Approx(partial_integral(Interval(12.6)),1e-8) == make_pair(Interval(6.4), Interval(20.6)));
      CHECK(Approx(partial_integral(Interval(14.5))) == make_pair(Interval(7), Interval(23.5)));
      CHECK(Approx(partial_integral(Interval(12.5,13))) == make_pair(Interval(6,6.5), Interval(20.5,21)));
      CHECK(Approx(partial_integral(Interval(13,14))) == make_pair(Interval(6,6.5), Interval(21,22.5)));
      CHECK(Approx(partial_integral(Interval(14,14.5))) == make_pair(Interval(6.5,7), Interval(22.5,23.5)));
      CHECK(Approx(partial_integral(Interval(12.5,14.5))) == make_pair(Interval(6.0,7.0), Interval(20.5,23.5)));
      CHECK(Approx(partial_integral(Interval(1.5,3.5))) == make_pair(Interval(1.5,3.5), Interval(3,7)));
      CHECK(Approx(partial_integral(Interval(9,21))) == make_pair(Interval(6,13.5), Interval(18,36.5)));
    });
  }

  SECTION("Test tube1")
  {
    SlicedTube x = tube_test_1();
    x.set_ith_slice(Interval(-4,2), 14);

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(x.tdomain()->t0_tf())) == make_pair(Interval(-85,7), Interval(-16,194)));
      CHECK(Approx(partial_integral(Interval(0.,46.))) == make_pair(Interval(-85,7), Interval(-16,194)));
      CHECK(Approx(partial_integral(Interval(7.))) == make_pair(Interval(-23), Interval(13)));
      CHECK(Approx(partial_integral(Interval(0.,7.))) == make_pair(Interval(-23,7.0), Interval(0,25)));
      CHECK(Approx(partial_integral(Interval(2.,6.))) == make_pair(Interval(-13,7), Interval(15,25)));
      CHECK(Approx(partial_integral(Interval(6.,7.))) == make_pair(Interval(-23,-13), Interval(13,19)));

      Interval integrale_lb = Interval::empty();
      Interval integrale_ub = Interval::empty();

      for(double t = 0.0 ; t <= 46.0 ; t += 0.2)
      {
        integrale_lb |= partial_integral(Interval(0, t)).first;
        integrale_ub |= partial_integral(Interval(0, t)).second;
      }

      CHECK(integrale_lb.is_subset(Interval(-85,7)));
      CHECK(integrale_ub.is_subset(Interval(-16,194)));
    });
  }

  SECTION("Test tube1(01)")
  {
    SlicedTube x = tube_test_1_01();

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0.,46.))) == make_pair(Interval(-85,7), Interval(-16,194)));
      CHECK(Approx(partial_integral(Interval(7.))) == make_pair(Interval(-23), Interval(13)));
      CHECK(Approx(partial_integral(Interval(0.,7.))) == make_pair(Interval(-23,7.0), Interval(0,25)));
      CHECK(Approx(partial_integral(Interval(2.,6.))) == make_pair(Interval(-13,7), Interval(15,25)));
      CHECK(Approx(partial_integral(Interval(6.,7.))) == make_pair(Interval(-23,-13), Interval(13,19)));
    });
  }
}

TEST_CASE("Computing integration, two interval bounds")
{
  SECTION("Test tube1")
  {
    SlicedTube x = tube_test_1();
    x.set_ith_slice(Interval(-4,2), 14);

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(Interval(20), Interval(20))) == Interval(0.));
      CHECK(Approx(integral(Interval(2.1), Interval(2.1))) == Interval(0.));
      CHECK(Approx(integral(Interval(12.2), Interval(12.2)),1e-8) == Interval(0.));
      CHECK(Approx(integral(Interval(12.2), Interval(12.2)),1e-8) == Interval(0.));
      CHECK(Approx(integral(Interval(17.), Interval(20.))) == Interval(12,24));
      CHECK(Approx(integral(Interval(28.), Interval(33.))) == Interval(17,31));
      CHECK(Approx(integral(Interval(20.), Interval(28.))) == Interval(51,88));
      CHECK(Approx(integral(Interval(17.), Interval(33.))) == Interval(80,143));
      CHECK(Approx(integral(Interval(33.), Interval(17.))) == Interval(-143,-80));
      CHECK(Approx(integral(Interval(17,20), Interval(28,33))) == Interval(51,143));
      CHECK(Approx(integral(Interval(28,33), Interval(17,20))) == Interval(-143,-51));
      CHECK(Approx(integral(Interval(22.5), Interval(23))) == Interval(4.5,6));
      CHECK(Approx(integral(Interval(8.5), Interval(10.5))) == Interval(-18,-9.5));
      CHECK(Approx(integral(Interval(0), Interval(7))) == Interval(-23,13));
      CHECK(Approx(integral(Interval(2), Interval(6))) == Interval(-19,4));
      CHECK(Approx(integral(Interval(0,2), Interval(6,7))) == Interval(-29,19));
      CHECK(Approx(integral(Interval(0), Interval(17))) == Interval(-85,-4));
      CHECK(Approx(integral(Interval(0), Interval(38))) == Interval(1,161));
      CHECK(Approx(integral(Interval(0), Interval(17,38))) == Interval(-85,161));
      CHECK(Approx(integral(Interval(10), Interval(13))) == Interval(-21,-11));
      CHECK(Approx(integral(Interval(17), Interval(20))) == Interval(12,24));
      CHECK(Approx(integral(Interval(13), Interval(17))) == Interval(-11,11));
      CHECK(Approx(integral(Interval(10,13), Interval(17))) == Interval(-32,11));
      CHECK(Approx(integral(Interval(13), Interval(17,20))) == Interval(-11,35));
      CHECK(Approx(integral(Interval(10,13), Interval(17,20))) == Interval(-32,35));
      CHECK(Approx(integral(Interval(5,10), Interval(31,42))) == Interval(-6,180));
    });
  }

  SECTION("Test tube1(01)")
  {
    SlicedTube x = tube_test_1_01();

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(Interval(20), Interval(20))) == Interval(0.));
      CHECK(Approx(integral(Interval(2.1), Interval(2.1))) == Interval(0.));
      CHECK(Approx(integral(Interval(12.2), Interval(12.2)),1e-8) == Interval(0.));
      CHECK(Approx(integral(Interval(12.2), Interval(12.2)),1e-8) == Interval(0.));
      CHECK(Approx(integral(Interval(17.), Interval(20.))) == Interval(12,24));
      CHECK(Approx(integral(Interval(28.), Interval(33.))) == Interval(17,31));
      CHECK(Approx(integral(Interval(20.), Interval(28.))) == Interval(51,88));
      CHECK(Approx(integral(Interval(17.), Interval(33.))) == Interval(80,143));
      CHECK(Approx(integral(Interval(33.), Interval(17.))) == Interval(-143,-80));
      CHECK(Approx(integral(Interval(17,20), Interval(28,33))) == Interval(51,143));
      CHECK(Approx(integral(Interval(28,33), Interval(17,20))) == Interval(-143,-51));
      CHECK(Approx(integral(Interval(22.5), Interval(23))) == Interval(4.5,6));
      CHECK(Approx(integral(Interval(8.5), Interval(10.5))) == Interval(-18,-9.5));
      CHECK(Approx(integral(Interval(0), Interval(7))) == Interval(-23,13));
      CHECK(Approx(integral(Interval(2), Interval(6))) == Interval(-19,4));
      CHECK(Approx(integral(Interval(0,2), Interval(6,7))) == Interval(-29,19));
      CHECK(Approx(integral(Interval(0), Interval(17))) == Interval(-85,-4));
      CHECK(Approx(integral(Interval(0), Interval(38))) == Interval(1,161));
      CHECK(Approx(integral(Interval(0), Interval(17,38))) == Interval(-85,161));
      CHECK(Approx(integral(Interval(10), Interval(13))) == Interval(-21,-11));
      CHECK(Approx(integral(Interval(17), Interval(20))) == Interval(12,24));
      CHECK(Approx(integral(Interval(13), Interval(17))) == Interval(-11,11));
      CHECK(Approx(integral(Interval(10,13), Interval(17))) == Interval(-32,11));
      CHECK(Approx(integral(Interval(13), Interval(17,20))) == Interval(-11,35));
      CHECK(Approx(integral(Interval(10,13), Interval(17,20))) == Interval(-32,35));
      CHECK(Approx(integral(Interval(5,10), Interval(31,42))) == Interval(-6,180));
    });
  }

  SECTION("Test tube4")
  {
    SlicedTube x = tube_test4();
    x.set(Interval(-1,1), Interval(10,11));

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(Interval(0,8), Interval(15,21))) == Interval(-0.5,36.5));
      CHECK(Approx(integral(Interval(0,8), Interval(9,21))) == Interval(-2,36.5));
    });
  }

  SECTION("Test tube4(05)")
  {
    SlicedTube x = tube_test4_05();

    check_integrals_in_both_modes(x,[&](auto integral, auto)
    {
      CHECK(Approx(integral(Interval(0,8), Interval(15,21))) == Interval(-0.5,36.5));
      CHECK(Approx(integral(Interval(0,8), Interval(9,21))) == Interval(-2,36.5));
    });
  }
}

TEST_CASE("Computing partial integration, two interval bounds")
{
  SECTION("Test tube1")
  {
    SlicedTube x = tube_test_1();
    x.set_ith_slice(Interval(-4,2), 14);

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0), Interval(0))) == make_pair(Interval(0.), Interval(0.)));
      CHECK(Approx(partial_integral(Interval(20), Interval(20))) == make_pair(Interval(0.), Interval(0.)));
      CHECK(Approx(partial_integral(Interval(22,23), Interval(24,25))) == make_pair(Interval(8,24), Interval(13,37)));
      CHECK(Approx(partial_integral(Interval(17,20), Interval(28,33))) == make_pair(Interval(51,80), Interval(88,143)));
      CHECK(Approx(partial_integral(Interval(28,33), Interval(17,20))) == make_pair(Interval(-80,-51), Interval(-143,-88)));
      CHECK(Approx(partial_integral(Interval(0.), Interval(7.))) == make_pair(Interval(-23), Interval(13)));
      CHECK(Approx(partial_integral(Interval(2.), Interval(6.))) == make_pair(Interval(-19), Interval(4)));
      CHECK(Approx(partial_integral(Interval(0,2), Interval(6,7))) == make_pair(Interval(-29,-13), Interval(-2,19)));
      CHECK(Approx(partial_integral(Interval(10,13), Interval(17,20))) == make_pair(Interval(-32,1), Interval(0,35)));
      CHECK(Approx(partial_integral(Interval(0.), Interval(46.))) == make_pair(Interval(-3), Interval(194)));
    });
  }

  SECTION("Test tube1(01)")
  {
    SlicedTube x = tube_test_1_01();

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0), Interval(0))) == make_pair(Interval(0.), Interval(0.)));
      CHECK(Approx(partial_integral(Interval(20), Interval(20))) == make_pair(Interval(0.), Interval(0.)));
      CHECK(Approx(partial_integral(Interval(22,23), Interval(24,25))) == make_pair(Interval(8,24), Interval(13,37)));
      CHECK(Approx(partial_integral(Interval(17,20), Interval(28,33))) == make_pair(Interval(51,80), Interval(88,143)));
      CHECK(Approx(partial_integral(Interval(28,33), Interval(17,20))) == make_pair(Interval(-80,-51), Interval(-143,-88)));
      CHECK(Approx(partial_integral(Interval(0.), Interval(7.))) == make_pair(Interval(-23), Interval(13)));
      CHECK(Approx(partial_integral(Interval(2.), Interval(6.))) == make_pair(Interval(-19), Interval(4)));
      CHECK(Approx(partial_integral(Interval(0,2), Interval(6,7))) == make_pair(Interval(-29,-13), Interval(-2,19)));
      CHECK(Approx(partial_integral(Interval(10,13), Interval(17,20))) == make_pair(Interval(-32,1), Interval(0,35)));
      CHECK(Approx(partial_integral(Interval(0.), Interval(46.))) == make_pair(Interval(-3), Interval(194)));
    });
  }

  SECTION("Test tube4")
  {
    SlicedTube x = tube_test4();
    x.set(Interval(-1,1), Interval(10,11));

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0.1,1.1), Interval(2.6,3.2)))
        == make_pair(Interval(1.5,3.1), Interval(3.0,6.2)));
      CHECK(Approx(partial_integral(Interval(8.6,9.9), Interval(13.2,13.6)),1e-8)
        == make_pair(Interval(-3.35,-2.3), Interval(1.95,4.7)));
    });
  }

  SECTION("Test tube4(05)")
  {
    SlicedTube x = tube_test4_05();

    check_integrals_in_both_modes(x,[&](auto, auto partial_integral)
    {
      CHECK(Approx(partial_integral(Interval(0.1,1.1), Interval(2.6,3.2)))
        == make_pair(Interval(1.5,3.1), Interval(3.0,6.2)));
      CHECK(Approx(partial_integral(Interval(8.6,9.9), Interval(13.2,13.6)),1e-8)
        == make_pair(Interval(-3.35,-2.3), Interval(1.95,4.7)));
    });
  }
}

TEST_CASE("Computing integration, overlapping interval bounds")
{
  SlicedTube x(create_tdomain({0,4},1.,true),Interval(1,3));

  check_integrals_in_both_modes(x,[&](auto integral, auto partial_integral)
  {
    CHECK(Approx(integral(Interval(1,3), Interval(2,4))) == Interval(-3,9));
    CHECK(Approx(integral(Interval(2,4), Interval(1,3))) == Interval(-9,3));
    CHECK(Approx(integral(Interval(1,3), Interval(1,3))) == Interval(-6,6));
    CHECK(Approx(integral(Interval(1,2), Interval(2,3))) == Interval(0,6));
    CHECK(Approx(integral(Interval(2,3), Interval(1,2))) == Interval(-6,0));
    CHECK(Approx(partial_integral(Interval(1,3), Interval(2,4))) == make_pair(Interval(-1,3), Interval(-3,9)));
    CHECK(Approx(partial_integral(Interval(2,4), Interval(1,3))) == make_pair(Interval(-3,1), Interval(-9,3)));
  });
}

TEST_CASE("Computing local integration of an unbounded tube")
{
  SlicedTube x(create_tdomain({0,3},1.,false),Interval());
  x.set_ith_slice(Interval(2,3),1);
  x.set_ith_slice(Interval(4,5),2);

  CHECK(x.integral(Interval(1.), Interval(3.)) == Interval(6,8));
  CHECK(x.integral(Interval(3.), Interval(1.)) == Interval(-8,-6));
  CHECK(x.integral(Interval(2.), Interval(2.)) == Interval(0.));
  CHECK(x.integral(Interval(0.), Interval(0.)) == Interval(0.));
  CHECK(x.integral(Interval(0.), Interval(2.)).is_unbounded());
  CHECK(x.integral(Interval(2.), Interval(0.)).is_unbounded());
}
