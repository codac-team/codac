/** 
 *  \file codac2_Interval.h
 * 
 *  This class reuses several functions developed for ibex::Interval.
 *  See ibex::Interval (IBEX lib, main author: Gilles Chabert)
 *    https://ibex-lib.readthedocs.io
 *  
 * ----------------------------------------------------------------------------
 *  \date       2024
 *  \author     Gilles Chabert, Simon Rohou
 *  \copyright  Copyright 2024 Codac Team
 *  \license    GNU Lesser General Public License (LGPL)
 */

#pragma once

#include <list>
#include <array>
#include <concepts>
#include <type_traits>
#include <gaol/gaol_interval.h>

// CODAC_GAOL_GUARDS: whether Codac calls GAOL through the guards it kept around
// GAOL 4, the one place where Codac chooses between the two interval
// arithmetics it can be built on. The choice follows the GAOL whose headers are
// included, so that Codac's libraries and every program including Codac's
// headers make the same one, with nothing for the build to pass on:
//
//  - 0 for GAOL v5 (https://github.com/Jordan08/GAOL), which Codac is built on
//    by default: GAOL v5 leaves the rounding upward after each operation, gives
//    the empty set where GAOL 4 gave intervals Codac had to correct (an
//    infinite double, log of an interval without positive numbers, the
//    intersection of disjoint intervals), computes unbounded cosh, asinh of
//    negative numbers and the roots of odd order of negative numbers itself,
//    and provides rad(), bisect(), inflate(), atan2, sign, the relations
//    between intervals (subset, interior, disjoint, equal) of IEEE 1788 and the
//    reverse functions (*_rel) of floor, sign, min, max, sinh, atan2 and of
//    the powers. Codac calls it directly, and takes from it every function it
//    provides.
//  - 1 for GAOL 4, the GAOL that IBEX bundles, which Codac is built on with the
//    developer option WITH_IBEX (see the top-level CMakeLists.txt): Codac
//    keeps the guards it had around it before GAOL v5, unchanged, to tell
//    whether a wrong result comes from GAOL v5.
//
// GAOL_MAJOR_VERSION comes from gaol/gaol_configuration.h, which
// gaol/gaol_interval.h includes: GAOL v5 defines it with every compiler, the
// GAOL 4 of IBEX defines it as 4, and Frederic Goualard's GAOL 4 does not
// define it with Visual C++ or MinGW, which gives 1 as well. The functions
// concerned are in the blocks "#if CODAC_GAOL_GUARDS" at the end of
// codac2_Interval_impl.h, among the elementary functions of
// codac2_Interval_operations_impl.h and in the bwd() functions of the
// operators of src/core/operators whose reverse GAOL v5 provides (atan2, ceil,
// floor, max, min, pow, sign and sinh), the only places of the library that
// read it; the tests read it too, for the results that differ between the two.
#if defined(GAOL_MAJOR_VERSION) && GAOL_MAJOR_VERSION >= 5
  #define CODAC_GAOL_GUARDS 0
#else
  #define CODAC_GAOL_GUARDS 1
#endif

#include "codac2_Index.h"
#include "codac2_Domain.h"
#include "codac2_assert.h"
#include "codac2_TypeInfo.h"
#include "codac2_BoolInterval.h"

namespace codac2
{
  class Interval;

  /**
   * \brief The integer types that the arithmetic operators of Interval take as
   * they are (see operator+(const Interval&, T) and the others at the end of
   * this file): every integer type but bool, as GAOL v5 has them
   * (gaol_detail::is_integer, in gaol/core/gaol_interval_detail.h).
   */
  template<typename T>
  concept IsIntervalIntegerType = std::integral<T> && !std::is_same_v<std::remove_cv_t<T>,bool>;

  template<>
  struct is_interval_based<Interval> : std::true_type {};

  template<>
  struct is_ctc<Interval> : std::false_type {};

  template<>
  struct is_sep<Interval> : std::false_type {};

  /**
   * \class Interval
   * \brief Interval class, for representing closed and connected subsets of \f$\mathbb{R}\f$.
   *
   * The class also encapsulates the interval representation provided by the Gaol library.
   * 
   *  This class reuses several functions developed for ibex::Interval.
   *  See ibex::Interval (IBEX lib, main author: Gilles Chabert)
   *    https://ibex-lib.readthedocs.io
   */
  class Interval : protected gaol::interval, public DomainInterface<Interval,double>
  {
    public:

      using DegeneratedType = double;

      /**
       * \brief Creates an interval \f$[-\infty,\infty]\f$
       */
      Interval();

      /**
       * \brief Creates a degenerate interval \f$[a,a]\f$, \f$a\in\mathbb{R}\f$
       * 
       * \param a single value contained in the resulting interval
       */
      Interval(double a);

      /**
       * \brief Creates an interval \f$[a,b]\f$, \f$a\in\mathbb{R}, b\in\mathbb{R}\f$
       * 
       * \param a lower bound of the interval
       * \param b upper bound of the interval
       */
      Interval(double a, double b);

      /**
       * \brief Creates an interval from another one
       * 
       * \param x the interval to be copied
       */
      Interval(const Interval& x);

      /**
       * \brief Create an interval \f$[a,a]\f$ from a fixed-sized array of size 1
       * 
       * \param array the array of doubles
       */
      explicit Interval(const std::array<double,1>& array);

      /**
       * \brief Create an interval \f$[a,b]\f$ from a fixed-sized array of size 2
       * 
       * \param array the array of doubles
       */
      explicit Interval(const std::array<double,2>& array);

      /**
       * \brief Create an interval as the hull of a list of values
       * 
       * \param l list of values contained in the resulting interval
       */
      Interval(std::initializer_list<double> l);

      /**
       * \brief Sets the value of this interval to [-oo,oo]
       * 
       * \note This function is used for template purposes.
       * 
       * \return a reference to this
       */
      Interval& init();

      /**
       * \brief Sets the value of this interval to x
       * 
       * \note This function is used for template purposes.
       * 
       * \param x the value for re-initialization
       * \return a reference to this
       */
      Interval& init(const Interval& x);

      /**
       * \brief Sets the bounds as the hull of a list of values
       * 
       * \note This function is separated from the constructor for py binding purposes.
       * 
       * \param l list of values contained in the resulting interval
       * \return a reference to this
       */
      Interval& init_from_list(const std::list<double>& l);

      /**
       * \brief Sets this to x
       * 
       * \param x real to be intervalized
       * \return a reference to this
       */
      Interval& operator=(double x);

      /**
       * \brief Sets this to x
       * 
       * \param x interval to be copied
       * \return a reference to this
       */
      Interval& operator=(const Interval& x);

      /**
       * \brief Comparison (equality) between two intervals
       * 
       * \param x interval to be compared with
       * \return true iff this and x are exactly the same intervals
       */
      bool operator==(const Interval& x) const;

      /**
       * \brief Comparison (non equality) between two intervals
       * 
       * \param x interval to be compared with
       * \return true iff this and x are not exactly the same intervals
       */
      bool operator!=(const Interval& x) const;

      /**
       * \brief Comparison (strict less-than) between this and x
       * 
       * The returned ``BoolInterval`` encloses the truth value of
       * \f$t<s\f$ for \f$t\in[\mathrm{this}]\f$ and \f$s\in[x]\f$.
       * 
       * \note Returns:
       *       - ``BoolInterval::EMPTY`` if this or x is empty
       *       - ``BoolInterval::TRUE`` iff \f$\mathrm{ub}([\mathrm{this}])<\mathrm{lb}([x])\f$
       *       - ``BoolInterval::FALSE`` iff \f$\mathrm{ub}([x])\leq\mathrm{lb}([\mathrm{this}])\f$
       *       - ``BoolInterval::UNKNOWN`` otherwise
       * 
       * \param x interval to be compared with
       * \return interval Boolean result
       */
      BoolInterval operator<(const Interval& x) const;

      /**
       * \brief Comparison (strict greater-than) between this and x
       * 
       * The returned BoolInterval encloses the truth value of
       * \f$t>s\f$ for \f$t\in[\mathrm{this}]\f$ and \f$s\in[x]\f$.
       * 
       * \note Returns:
       *       - ``BoolInterval::EMPTY`` if this or x is empty
       *       - ``BoolInterval::TRUE`` iff \f$\mathrm{lb}([\mathrm{this}])>\mathrm{ub}([x])\f$
       *       - ``BoolInterval::FALSE`` iff \f$\mathrm{lb}([x])\geq\mathrm{ub}([\mathrm{this}])\f$
       *       - ``BoolInterval::UNKNOWN`` otherwise
       * 
       * \param x interval to be compared with
       * \return interval Boolean result
       */
      BoolInterval operator>(const Interval& x) const;

      /**
       * \brief Returns the lower bound of this
       * 
       * \return lower bound
       */
      double lb() const;

      /**
       * \brief Returns the upper bound of this
       * 
       * \return upper bound
       */
      double ub() const;
      
      /**
       * \brief Returns the midpoint of this
       * 
       * \note The return point is guaranteed to be included
       *       in this but not necessarily to be the closest 
       *       floating point from the real midpoint.
       *       In particular, cases are:
       *       - [empty]    -> Quiet NaN
       *       - [-oo,+oo]  -> mid = 0.0
       *       - [-oo,b]    -> mid = -MAXREAL
       *       - [a,+oo]    -> mid = MAXREAL
       *       - [a,b]      -> mid ~ a + .5*(b-a)
       *
       * \return midpoint
       */
      double mid() const;

      /**
       * \brief Returns the magnitude of this 
       * i.e. max(|lower bound|, |upper bound|).
       * 
       * \return the magnitude of the interval
       */
      double mag() const;

      /**
       * \brief Returns the mignitude of this 
       * 
       * +(lower bound) if lower_bound > 0
       * -(upper bound) if upper_bound < 0
       * 0 otherwise.
       * 
       * \return the mignitude of the interval
       */
      double mig() const;

      /**
       * \brief Returns the signed magnitude of this 
       * i.e. lower bound if |lower bound|>|upper bound|, upper bound otherwise.
       * 
       * \return the signed magnitude of the interval
       */
      double smag() const;

      /**
       * \brief Returns the signed mignitude of this 
       * 
       * lower bound if lower_bound > 0,
       * upper bound if upper_bound < 0,
       * 0 otherwise.
       * 
       * \return the signed mignitude of the interval
       */
      double smig() const;

      /**
       * \brief Returns a random value inside the interval
       *
       * \note The seed of the pseudo-random number generator is 
       *       voluntarily initialized outside this function, on demand.
       * 
       * \note In case of infinite bounds, only floating point values
       *       can be returned.
       *
       * \return random value
       */
      double rand() const;

      /**
       * \brief Returns the radius of this
       * 
       * \return the radius, or 0 if this is empty
       */
      double rad() const;

      /**
       * \brief Returns the diameter of this
       * 
       * \return the diameter, or 0 if this is empty
       */
      double diam() const;

      /**
       * \brief Returns the diameter of this
       * 
       * \note This function is used for template purposes. See diam()
       * 
       * \return the diameter, or 0 if this is empty
       */
      double volume() const;

      /**
       * \brief Returns the dimension of this (which is always )
       * 
       * \note This function is used for template purposes.
       * 
       * \return 1
       */
      Index size() const;
    
      /**
       * \brief Sets this interval to the empty set
       */
      void set_empty();

      /**
       * \brief Tests if this is empty
       * 
       * \return true in case of empty set
       */
      bool is_empty() const;

      /**
       * \brief Tests if this contains x
       * 
       * \note x can also be an "open bound", i.e., infinity.
       * So this function is not restricted to a set-membership
       * interpretation.
       * 
       * \param x real value
       * \return true if this contains x
       */
      bool contains(const double& x) const;

      /**
       * \brief Tests if the interior of this contains x
       * 
       * \param x real value
       * \return true if the interior of this contains x
       */
      bool interior_contains(const double& x) const;

      /**
       * \brief Tests if one of the bounds of this is infinite
       *
       * \note An empty interval is always bounded
       * 
       * \return true if of the bounds of this is infinite
       */
      bool is_unbounded() const;

      /**
       * \brief Tests if this is degenerated, that is, in the
       * form of \f$[a,a]\f$
       *
       * \note An empty interval is considered here as degenerated
       * 
       * \return true if this is degenerated
       */
      bool is_degenerated() const;

      /**
       * \brief Tests if this is an integer, that is, in the
       * form of \f$[n,n]\f$ where n is an integer
       *
       * \return true if this is an integer singleton
       */
      bool is_integer() const;

      /**
       * \brief Checks whether the interval has integer lower and upper bounds.
       *
       * \return ``true`` if this has integer lower and upper bounds; ``false`` otherwise.
       */
      bool has_integer_bounds() const;

      /**
       * \brief Tests if this and x intersect
       * 
       * \param x the other interval
       * \return true if the intervals intersect
       */
      bool intersects(const Interval &x) const;

      /**
       * \brief Tests if this and x do not intersect
       * 
       * \param x the other interval
       * \return true if the intervals are disjoint
       */
      bool is_disjoint(const Interval& x) const;

      /**
       * \brief Tests if this and x intersect and their intersection
       * has a non-null volume
       * 
       * \param x the other interval
       * \return true if some interior points (of this or x) belong to their intersection
       */
      bool overlaps(const Interval &x) const;

      /**
       * \brief Tests if this is a subset of x
       *
       * \note If this is empty, always returns true
       * 
       * \param x the other interval
       * \return true iff this interval is a subset of x
       */
      bool is_subset(const Interval& x) const;

      /**
       * \brief Tests if this is a subset of x and not x itself
       *
       * \note In particular, \f$[-\infty,\infty]\f$ is not a strict
       * subset of \f$[-\infty,\infty]\f$ and \f$\varnothing\f$ is not 
       * a strict subset of \f$\varnothing\f$, although in both cases,
       * the first is inside the interior of the second.
       * 
       * \param x the other interval
       * \return true iff this interval is a strict subset of x
       */
      bool is_strict_subset(const Interval& x) const;

      /**
       * \brief Tests if this is in the interior of x
       * 
       * \note In particular, \f$[-\infty,\infty]\f$ is in the interior
       * of \f$[-\infty,\infty]\f$ and \f$\varnothing\f$ is in the 
       * interior of \f$\varnothing\f$.
       * 
       * \param x the other interval
       * \return true iff this interval is in the interior of x
       */
      bool is_interior_subset(const Interval& x) const;

      /**
       * \brief Tests if this is in the interior of x and different from x
       * 
       * \note In particular, \f$[-\infty,\infty]\f$ is not strictly in the 
       * interior of \f$[-\infty,\infty]\f$ and \f$\varnothing\f$ is not strictly
       * in the interior of \f$\varnothing\f$.
       * 
       * \param x the other interval
       * \return true iff this interval is a strict interior subset of x
       */
      bool is_strict_interior_subset(const Interval& x) const;

      /**
       * \brief Tests if this is a superset of x
       *
       * \note If this is empty, always returns true
       * 
       * \param x the other interval
       * \return true iff this interval is a superset of x
       */
      bool is_superset(const Interval& x) const;

      /**
       * \brief Tests if this is a superset of x and different from x
       *
       * \see is_strict_subset()
       * 
       * \param x the other interval
       * \return true iff this interval is a strict superset of x
       */
      bool is_strict_superset(const Interval& x) const;

      /**
       * \brief Adds [-rad,+rad] to this
       * 
       * \param rad the radius of the inflation
       * \return a reference to this
       */
      Interval& inflate(const double& rad);

      /**
       * \brief Tests if this can be bisected into two non-degenerated intervals
       * 
       * \note Examples of non bisectable intervals are [0,next_float(0)] or [DBL_MAX,+oo).
       * 
       * \return true iff this can be bisected
       */
      bool is_bisectable() const;

      /**
       * \brief Bisects this into two subintervals
       * 
       * \pre is_bisectable() must be true
       * \pre 0 < ratio < 1
       * \param ratio optional proportion of split (0.5 corresponds to middle)
       * \return a pair of resulting subintervals
       */
      std::pair<Interval,Interval> bisect(float ratio = 0.49) const;

      /**
       * \brief Computes the complementary of this
       * 
       * \param compactness optional boolean to obtain or not disjoint intervals
       * \return a vector of complementary intervals
       */
      std::vector<Interval> complementary(bool compactness = true) const;

      /**
       * \brief Computes the result of \f$[x]\backslash[y]\f$
       * 
       * \param y interval to remove from this
       * \param compactness optional boolean to obtain or not disjoint intervals
       * \return a vector of resulting diff intervals
       */
      std::vector<Interval> diff(const Interval& y, bool compactness = true) const;

      /**
       * \brief Self union of this and x
       * 
       * \param x the other interval
       * \return a reference to this
       */
      Interval& operator|=(const Interval& x);

      /**
       * \brief Self intersection of this and x
       * 
       * \param x the other interval
       * \return a reference to this
       */
      Interval& operator&=(const Interval& x);

      /**
       * \brief Self addition of this and a real x
       * 
       * \param x the real to add
       * \return a reference to this
       */
      Interval& operator+=(double x);

      /**
       * \brief Self addition of this and x
       * 
       * \param x the other interval
       * \return a reference to this
       */
      Interval& operator+=(const Interval& x);

      /**
       * \brief Substraction of this
       * 
       * \return (- this)
       */
      Interval operator-() const;

      /**
       * \brief Self substraction of this and a real x
       * 
       * \param x the real to substract
       * \return a reference to this
       */
      Interval& operator-=(double x);

      /**
       * \brief Self substraction of this and x
       * 
       * \param x the other interval
       * \return a reference to this
       */
      Interval& operator-=(const Interval& x);

      /**
       * \brief Self multiplication of this and a real x
       * 
       * \param x the real to multiply
       * \return a reference to this
       */
      Interval& operator*=(double x);

      /**
       * \brief Self multiplication of this and x
       * 
       * \param x the other interval
       * \return a reference to this
       */
      Interval& operator*=(const Interval& x);

      /**
       * \brief Self division of this and a real x
       * 
       * \param x the real to divide
       * \return a reference to this
       */
      Interval& operator/=(double x);

      /**
       * \brief Self division of this and x
       * 
       * \note This computation is more efficient than
       * the non-self div operator, because it calculates
       * the union of this/x as intermediate result.
       * 
       * \param x the other interval
       * \return a reference to this
       */
      Interval& operator/=(const Interval& x);

      /**
       * \brief Provides an empty interval
       * 
       * \return an empty set
       */
      static Interval empty();

      /**
       * \brief Provides an interval for \f$[0]\f$
       * 
       * \return an interval containing \f$0\f$
       */
      static Interval zero();

      /**
       * \brief Provides an interval for \f$[1]\f$
       * 
       * \return an interval containing \f$1\f$
       */
      static Interval one();

      /**
       * \brief Provides an interval for \f$[\frac{\pi}{2}]\f$
       * 
       * \return an interval containing \f$\frac{\pi}{2}\f$
       */
      static Interval half_pi();

      /**
       * \brief Provides an interval for \f$[\pi]\f$
       * 
       * \return an interval containing \f$\pi\f$
       */
      static Interval pi();

      /**
       * \brief Provides an interval for \f$[2\pi]\f$
       * 
       * \return an interval containing \f$2\pi\f$
       */
      static Interval two_pi();
      
      friend std::ostream& operator<<(std::ostream& os, const Interval& x);

      // Getting 'inaccessible' operators from GAOL, required for pybind11
      
        void* operator new(std::size_t size)
        { 
          return ::operator new(size); 
        }

        void operator delete(void* ptr)
        { 
          ::operator delete(ptr); 
        }

    protected:
      
      Interval(const gaol::interval& x);

      #define _dec_friend_interval2_arithm_op(f) \
        friend Interval f(double, const Interval&); \
        friend Interval f(const Interval&, double); \
        friend Interval f(const Interval&, const Interval&); \

      _dec_friend_interval2_arithm_op(operator&)
      _dec_friend_interval2_arithm_op(operator|)
      _dec_friend_interval2_arithm_op(operator+)
      _dec_friend_interval2_arithm_op(operator-)
      _dec_friend_interval2_arithm_op(operator*)
      _dec_friend_interval2_arithm_op(operator/)

      // The arithmetic operators with an integer (see the end of this file)
      #define _dec_friend_interval2_integer_arithm_op(f) \
        template<IsIntervalIntegerType T> friend Interval f(T, const Interval&); \
        template<IsIntervalIntegerType T> friend Interval f(const Interval&, T); \

      _dec_friend_interval2_integer_arithm_op(operator+)
      _dec_friend_interval2_integer_arithm_op(operator-)
      _dec_friend_interval2_integer_arithm_op(operator*)
      _dec_friend_interval2_integer_arithm_op(operator/)

      #define _dec_friend_interval2_unary_op(f) \
        friend Interval f(const Interval&); \

      _dec_friend_interval2_unary_op(sqr)
      _dec_friend_interval2_unary_op(sqrt)
      _dec_friend_interval2_unary_op(exp)
      _dec_friend_interval2_unary_op(log)
      _dec_friend_interval2_unary_op(cos)
      _dec_friend_interval2_unary_op(sin)
      _dec_friend_interval2_unary_op(tan)
      _dec_friend_interval2_unary_op(acos)
      _dec_friend_interval2_unary_op(asin)
      _dec_friend_interval2_unary_op(atan)
      _dec_friend_interval2_unary_op(cosh)
      _dec_friend_interval2_unary_op(sinh)
      _dec_friend_interval2_unary_op(tanh)
      _dec_friend_interval2_unary_op(acosh)
      _dec_friend_interval2_unary_op(asinh)
      _dec_friend_interval2_unary_op(atanh)
      _dec_friend_interval2_unary_op(abs)
      _dec_friend_interval2_unary_op(sign)
      _dec_friend_interval2_unary_op(integer)
      _dec_friend_interval2_unary_op(floor)
      _dec_friend_interval2_unary_op(ceil)

      #define _dec_friend_interval2_binary_op(f) \
        friend Interval f(const Interval&, const Interval&); \

      _dec_friend_interval2_binary_op(max)
      _dec_friend_interval2_binary_op(min)
      _dec_friend_interval2_binary_op(atan2)

      friend Interval pow(const Interval&, int);
      friend Interval pow(const Interval&, double);

      _dec_friend_interval2_binary_op(pow)

      friend Interval root(const Interval&, int);
      friend Interval chi(const Interval&, const Interval&, const Interval&);

      friend struct AbsOp;
      friend struct AcosOp;
      friend struct AddOp;
      friend struct ChiOp;
      friend struct DivOp;
      friend struct MulOp;
      friend struct SubOp;
      friend struct AsinOp;
      friend struct AtanOp;
      friend struct Atan2Op;
      friend struct CosOp;
      friend struct CoshOp;
      friend struct DetOp;
      friend struct ExpOp;
      friend struct LogOp;
      friend struct PowOp;
      // The bwd() of these operators call the reverse functions of GAOL v5
      // (floor_rel(), max_rel(), min_rel() and sign_rel()) on the gaol::interval
      // of their arguments, as the operators above do (CeilOp through the
      // floor_rel() of the opposites).
      friend struct CeilOp;
      friend struct FloorOp;
      friend struct MaxOp;
      friend struct MinOp;
      friend struct SignOp;
      friend struct SinOp;
      friend struct SinhOp;
      friend struct SqrOp;
      friend struct SqrtOp;
      friend struct TanOp;
      friend struct TanhOp;
  };
      
  /**
   * \brief Streams out this
   * 
   * \param os the stream to be updated
   * \param x the interval to stream out
   * \return a reference to the updated stream
   */
  std::ostream& operator<<(std::ostream& os, const Interval& x);

  /**
   * \brief Codac defined literals allowing to produce an interval from a double
   * 
   * \param x value to convert into an interval object
   * \return the interval \f$[x]\f$
   */
  Interval operator""_i(long double x);

  /**
   * @brief Returns the previous representable double-precision floating-point value before x.
   *
   * This function computes the largest double value that is strictly less than the input value x,
   * effectively moving one step down in the floating-point representation.
   * 
   * \see For obtaining the next representable double value greater than x, use ``next_float()``.
   *
   * \param x The input double value.
   * \return The previous representable double value before x.
   */
  double prev_float(double x);

  /**
   * \brief Returns the next representable double-precision floating-point value after x.
   *
   * This function computes the smallest double value that is strictly greater than the input value x,
   * effectively moving one step up in the floating-point representation.
   * 
   * \see For obtaining the previous representable double value less than x, use ``prev_float()``.
   *
   * \param x The input double value.
   * \return The next representable double value after x.
   */
  double next_float(double x);

  /**
   * \brief Returns the intersection of two intervals: \f$[x]\cap[y]\f$
   * 
   * \note Returns an empty interval if there is no intersection.
   * 
   * \param x interval value
   * \param y interval value
   * \return intersection result
   */
  Interval operator&(const Interval& x, const Interval& y);

  /**
   * \brief Returns the squared-union of an interval and a real: \f$[x]\sqcup\{y\}\f$
   * 
   * \note The squared-union is defined as: \f$[x]\sqcup[y]=\left[[x]\cup[y]\right]\f$
   * 
   * \param x interval value
   * \param y real value
   * \return squared-union result
   */
  Interval operator|(const Interval& x, double y);

  /**
   * \brief Returns the squared-union of two intervals: \f$[x]\sqcup[y]\f$
   * 
   * \note The squared-union is defined as: \f$[x]\sqcup[y]=\left[[x]\cup[y]\right]\f$
   * 
   * \param x interval value
   * \param y interval value
   * \return squared-union result
   */
  Interval operator|(const Interval& x, const Interval& y);

  /**
   * \brief Returns this
   * 
   * \note This operator is only provided for consistency purposes.
   * 
   * \param x interval value
   * \return the same interval
   */
  const Interval& operator+(const Interval& x);

  /**
   * \brief Returns \f$[x]+y\f$ with \f$y\in\mathbb{R}\f$
   * 
   * \param x interval value
   * \param y real value
   * \return the addition result
   */
  Interval operator+(const Interval& x, double y);

  /**
   * \brief Returns \f$x+[y]\f$ with \f$x\in\mathbb{R}\f$
   * 
   * \param x real value
   * \param y interval value
   * \return the addition result
   */
  Interval operator+(double x, const Interval& y);

  /**
   * \brief Returns \f$[x]+[y]\f$
   * 
   * \param x interval value
   * \param y interval value
   * \return the addition result
   */
  Interval operator+(const Interval& x, const Interval& y);

  /**
   * \brief Returns \f$[x]-y\f$ with \f$y\in\mathbb{R}\f$
   * 
   * \param x interval value
   * \param y real value
   * \return the substraction result
   */
  Interval operator-(const Interval& x, double y);

  /**
   * \brief Returns \f$x-[y]\f$ with \f$x\in\mathbb{R}\f$
   * 
   * \param x real value
   * \param y interval value
   * \return the substraction result
   */
  Interval operator-(double x, const Interval& y);

  /**
   * \brief Returns \f$[x]-[y]\f$
   * 
   * \param x interval value
   * \param y interval value
   * \return the substraction result
   */
  Interval operator-(const Interval& x, const Interval& y);

  /**
   * \brief Returns \f$[x]*y\f$ with \f$y\in\mathbb{R}\f$
   * 
   * \param x interval value
   * \param y real value
   * \return the multiplication result
   */
  Interval operator*(const Interval& x, double y);

  /**
   * \brief Returns \f$x*[y]\f$ with \f$x\in\mathbb{R}\f$
   * 
   * \param x real value
   * \param y interval value
   * \return the multiplication result
   */
  Interval operator*(double x, const Interval& y);

  /**
   * \brief Returns \f$[x]*[y]\f$
   * 
   * \param x interval value
   * \param y interval value
   * \return the multiplication result
   */
  Interval operator*(const Interval& x, const Interval& y);

  /**
   * \brief Returns \f$[x]/y\f$ with \f$y\in\mathbb{R}\f$
   * 
   * \param x interval value
   * \param y real value
   * \return the division result
   */
  Interval operator/(const Interval& x, double y);

  /**
   * \brief Returns \f$x/[y]\f$ with \f$x\in\mathbb{R}\f$
   * 
   * \param x real value
   * \param y interval value
   * \return the division result
   */
  Interval operator/(double x, const Interval& y);

  /**
   * \brief Returns \f$[x]/[y]\f$
   * 
   * \param x interval value
   * \param y interval value
   * \return the division result
   */
  Interval operator/(const Interval& x, const Interval& y);

  // The arithmetic operators with an integer n, in either order. GAOL v5 has
  // them for gaol::interval (gaol/core/gaol_interval_core.h): it computes with
  // the tightest interval containing n, where the conversion of n to a double
  // could give a double that is not n (an integer beyond 2^53). Found for an
  // Interval too, by argument-dependent lookup since Interval derives from
  // gaol::interval, they made each expression of an Interval and an integer
  // ambiguous with the operators of Interval with a double declared above
  // ("ambiguous overload for 'operator*' (operand types are 'int' and
  // 'codac2::Interval')", as in 2*x or Interval::pi()/2): the integer is an
  // exact match for GAOL's, the Interval for Codac's. These templates are an
  // exact match for both operands, and are chosen. With GAOL v5, they call
  // GAOL's operators with an integer; with the GAOL 4 of IBEX (WITH_IBEX),
  // which has none, they convert n to a double, as the implicit conversion did
  // before (see the block "#if CODAC_GAOL_GUARDS" of codac2_Interval_impl.h).

  /**
   * \brief Returns \f$[x]+n\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param x interval value
   * \param n integer value
   * \return the addition result
   */
  template<IsIntervalIntegerType T>
  Interval operator+(const Interval& x, T n);

  /**
   * \brief Returns \f$n+[y]\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param n integer value
   * \param y interval value
   * \return the addition result
   */
  template<IsIntervalIntegerType T>
  Interval operator+(T n, const Interval& y);

  /**
   * \brief Returns \f$[x]-n\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param x interval value
   * \param n integer value
   * \return the subtraction result
   */
  template<IsIntervalIntegerType T>
  Interval operator-(const Interval& x, T n);

  /**
   * \brief Returns \f$n-[y]\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param n integer value
   * \param y interval value
   * \return the subtraction result
   */
  template<IsIntervalIntegerType T>
  Interval operator-(T n, const Interval& y);

  /**
   * \brief Returns \f$[x]\cdot n\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param x interval value
   * \param n integer value
   * \return the multiplication result
   */
  template<IsIntervalIntegerType T>
  Interval operator*(const Interval& x, T n);

  /**
   * \brief Returns \f$n\cdot[y]\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param n integer value
   * \param y interval value
   * \return the multiplication result
   */
  template<IsIntervalIntegerType T>
  Interval operator*(T n, const Interval& y);

  /**
   * \brief Returns \f$[x]/n\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param x interval value
   * \param n integer value
   * \return the division result
   */
  template<IsIntervalIntegerType T>
  Interval operator/(const Interval& x, T n);

  /**
   * \brief Returns \f$n/[y]\f$ with \f$n\in\mathbb{Z}\f$
   * 
   * \param n integer value
   * \param y interval value
   * \return the division result
   */
  template<IsIntervalIntegerType T>
  Interval operator/(T n, const Interval& y);

  // The comparisons x < a and x > a of an Interval x with a number a, a
  // floating-point number or an integer as above. GAOL v5 has operator< and
  // operator> of a gaol::interval with a double and with an integer
  // (gaol/core/gaol_interval_core.h), which return a bool. Found by
  // argument-dependent lookup, they made x < 1. and x > 1 ambiguous with
  // Interval::operator<(const Interval&) and Interval::operator>(const
  // Interval&), as for the arithmetic operators above: the number is an exact
  // match for GAOL's, x for Codac's. These templates are an exact match for
  // both operands, and are chosen: they compare x with the degenerate interval
  // [a,a], as the implicit conversion of a to an Interval did before, and
  // return a BoolInterval. a < x is left to GAOL, as it was with GAOL 4.

  /**
   * \brief Comparison (strict less-than) between x and the number a
   * 
   * \param x interval value
   * \param a number, compared as the degenerate interval \f$[a,a]\f$
   * \return interval Boolean result, that of x < Interval(a)
   */
  template<typename T>
    requires std::floating_point<T> || IsIntervalIntegerType<T>
  BoolInterval operator<(const Interval& x, T a);

  /**
   * \brief Comparison (strict greater-than) between x and the number a
   * 
   * \param x interval value
   * \param a number, compared as the degenerate interval \f$[a,a]\f$
   * \return interval Boolean result, that of x > Interval(a)
   */
  template<typename T>
    requires std::floating_point<T> || IsIntervalIntegerType<T>
  BoolInterval operator>(const Interval& x, T a);
}

#include "codac2_Interval_impl.h"
