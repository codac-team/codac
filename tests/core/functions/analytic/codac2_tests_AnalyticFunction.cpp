/** 
 *  Codac tests
 * ----------------------------------------------------------------------------
 *  \date       2024
 *  \author     Simon Rohou, Damien Massé
 *  \copyright  Copyright 2024 Codac Team
 *  \license    GNU Lesser General Public License (LGPL)
 */

#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include <codac2_AnalyticFunction.h>
#include <codac2_CtcInverse.h>
#include <cmath>
#include <codac2_Approx.h>
#include <codac2_math.h>

using namespace std;
using namespace codac2;

auto create_f()
{
  ScalarVar x;
  return AnalyticFunction({x}, x*cos(x));
}

TEST_CASE("AnalyticFunction - eval_analytic")
{
  {
    ScalarVar x;
    AnalyticFunction f({x}, x-x);
    auto result = f.eval_analytic(Interval(-1,1));
    CHECK(result.a == Interval(-2,2));
    CHECK(result.m == Interval(0));
    CHECK(result.da(0,0) == 0);
    CHECK(result.def_domain);
  }

  {
    VectorVar v(2);
    AnalyticFunction f({v}, vec(v[0],v[0]+v[1]));
    auto result = f.eval_analytic(Vector({2,3}));
    CHECK(result.a == IntervalVector({2,5}));
    CHECK(result.m == IntervalVector({2,5}));
    CHECK(result.da(0,0) == 1);
    CHECK(result.da(0,1) == 0);
    CHECK(result.da(1,0) == 1);
    CHECK(result.da(1,1) == 1);
    CHECK(result.def_domain);
  }

  {
    ScalarVar x;
    AnalyticFunction f({x}, mat(vec(+x,3*x),vec(2*x,4*x)));
    auto result = f.eval_analytic(Interval(2));
    CHECK(result.a == IntervalMatrix({{2,4},{6,8}}));
    CHECK(result.m == IntervalMatrix({{2,4},{6,8}}));
    CHECK(result.da.rows() == 4);
    CHECK(result.da.cols() == 1);
    CHECK(result.def_domain);
  }
}

TEST_CASE("AnalyticFunction - chi")
{
  ScalarVar x, y;
  AnalyticFunction f({x}, chi(x,0.,1.));

  CHECK(f.eval(EvalMode::NATURAL,Interval(-1,1)) == Interval(0,1));
  CHECK(f.eval(Interval(-1,1)) == Interval(0,1));
  CHECK(f.eval(Interval(0,1)) == Interval(0,1));
  CHECK_FALSE(f.eval_analytic(Interval(0,1)).def_domain);
  CHECK(f.eval(EvalMode::CENTERED,Interval(-1,0)) == 0.);
  CHECK(f.eval(EvalMode::CENTERED,Interval(1,2)) == 1.);

  // Only the active branch must have a valid derivative.
  AnalyticFunction g({x,y}, chi(x,y,sign(y)));
  CHECK(g.eval_analytic(Interval(-1,0),Interval(-2,1)).def_domain);
  CHECK_FALSE(g.eval_analytic(Interval(1,2),Interval(-2,1)).def_domain);
  CHECK(g.eval(Interval(-1,0),Interval(-2,1)) == Interval(-2,1));
  CHECK(g.eval(Interval(1,2),Interval(-2,1)) == Interval(-1,1));

  ScalarType a(Interval(-2,1),true), b(Interval(-1,1),false);
  CHECK(ChiOp::fwd_natural(ScalarType(Interval(-1,0),true),a,b).def_domain);
  CHECK_FALSE(ChiOp::fwd_natural(ScalarType(Interval(1,2),true),a,b).def_domain);
  CHECK_FALSE(ChiOp::fwd_natural(ScalarType(Interval(0,1),true),a,a).def_domain);
}

TEST_CASE("AnalyticFunction")
{
  std::array<EvalMode,3> modes {
    EvalMode::NATURAL,
    EvalMode::CENTERED,
    EvalMode::NATURAL | EvalMode::NATURAL
  };

  for(const auto& m : modes) // try all available evaluation modes
  {
    {
      /*
      def invalid_function():  
        x = ScalarVar();
        f = AnalyticFunction({3}, cos(x));

      self.assertRaises(ValueError, invalid_function);
      */
    }

    {
      ScalarVar x;
      CHECK(x.size() == 1);

      VectorVar y(3);
      CHECK(y.size() == 3);

      {
        AnalyticFunction f({x}, x);
	CHECK(f.output_shape()==std::pair<Index,Index>(1,1));
        CHECK(Approx(f.eval(m, Interval(0))) == 0);
      }
      {
        AnalyticFunction f({x}, x+Interval(2));
	CHECK(f.output_shape()==std::pair<Index,Index>(1,1));
        CHECK(Approx(f.eval(m, Interval(3))) == 5);
      }
      {
        AnalyticFunction f({x}, x+x);
        CHECK(Approx(f.eval(m, Interval(2))) == 4);
      }
      {
        AnalyticFunction f({x}, x+x+2);
        CHECK(Approx(f.eval(m, Interval(2))) == 6);
      }
      {
        AnalyticFunction f({x}, pow(x,2));
        CHECK(Approx(f.eval(m, Interval(3))) == 9);
      }
      {
        AnalyticFunction f({x}, sqr(x));
        CHECK(Approx(f.eval(m, Interval(3))) == 9);
      }
      {
        AnalyticFunction f({x}, pow(0.+x,1.*x));
        CHECK(Approx(f.eval(m, Interval(3))) == 27);
      }
      {
        AnalyticFunction f({x}, cos(x));
        CHECK(Approx(f.eval(m, Interval(0))) == 1);
      }

      {
        AnalyticFunction f({x}, vec(x,x));
	CHECK(f.output_shape()==std::pair<Index,Index>(2,1));
        CHECK(Approx(f.eval(m, 1)) == IntervalVector({1,1}));
      }
    }

    {
      CHECK(AnalyticFunction({}, +Interval(4,5)).output_shape()==std::pair<Index,Index>(1,1));
      CHECK(AnalyticFunction({}, +Interval(4,5)).eval(m) == Interval(4,5));
      CHECK(AnalyticFunction({}, +4).eval(m) == 4);
      CHECK(AnalyticFunction({}, +4.).eval(m) == 4.);
      CHECK(AnalyticFunction({}, Vector({2,9})).eval(m) == Vector({2,9}));
      CHECK(AnalyticFunction({}, IntervalVector(3)).eval(m) == IntervalVector({{-oo,oo},{-oo,oo},{-oo,oo}}));

      ScalarVar x1;
      ScalarVar x2;
      VectorVar v1(2);
      VectorVar v2(2);

      // ======> ScalarVar

      // .def("__pos__",  {}(const ScalarVar& e1);
      CHECK(AnalyticFunction({x1}, +x1).eval(m, 5.) == 5.);
      // .def("__add__",  {}(const ScalarVar& e1, const ScalarVar& e2);
      CHECK(AnalyticFunction({x1,x2}, x1+x2).eval(m, 5.,6.) == 11.);
      // .def("__add__",  {}(const ScalarVar& e1, const Interval& e2);
      CHECK(AnalyticFunction({x1}, x1+Interval(3)).eval(m, 5.) == 8.);
      // .def("__radd__", {}(const ScalarVar& e1, const Interval& e2);
      CHECK(AnalyticFunction({x1}, Interval(3)+x1).eval(m, 5.) == 8.);
      // .def("__neg__",  {}(const ScalarVar& e1);
      CHECK(AnalyticFunction({x2}, -x2).eval(m, 6.) == -6.);
      // .def("__sub__",  {}(const ScalarVar& e1, const ScalarVar& e2);
      CHECK(AnalyticFunction({x1,x2}, x1-x2).eval(m, 5.,6.) == -1.);
      // .def("__sub__",  {}(const ScalarVar& e1, const Interval& e2);
      CHECK(AnalyticFunction({x1}, x1-Interval(2.)).eval(m, 5.) == 3.);
      // .def("__rsub__", {}(const ScalarVar& e1, const Interval& e2);
      CHECK(AnalyticFunction({x1}, Interval(2.)-x1).eval(m, 5.) == -3.);
      // .def("__mul__",  {}(const ScalarVar& e1, const ScalarVar& e2);
      CHECK(AnalyticFunction({x1,x2}, x1*x2).eval(m, 5.,6.) == 30.);
      // .def("__mul__",  {}(const ScalarVar& e1, const Interval& e2);
      CHECK(AnalyticFunction({x1}, x1*Interval(6.)).eval(m, 5.) == 30.);
      // .def("__rmul__", {}(const ScalarVar& e1, const Interval& e2);
      CHECK(AnalyticFunction({x1}, Interval(6.)*x1).eval(m, 5.) == 30.);
      // .def("__mul__",  {}(const ScalarVar& e1, const VectorVar& e2);
      CHECK(AnalyticFunction({v1,v2}, v1[0]*v2).eval(m, Vector({5.,10.}),IntervalVector({3,3})) == Vector({15,15}));
      // .def("__mul__",  {}(const ScalarVar& e1, const IntervalVector& e2);
      CHECK(AnalyticFunction({x1}, x1*IntervalVector({{-2,3},{0,1}})).eval(EvalMode::CENTERED,5.) == IntervalVector({{-10,15},{0,5}}));
      // .def("__truediv__",  {}(const ScalarVar& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1,x2}, x1/x2).eval(m, 1.,10.)) == 0.1);
      // .def("__truediv__",  {}(const ScalarVar& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, x1/Interval(10)).eval(m, 1.)) == 0.1);
      // .def("__rtruediv__", {}(const ScalarVar& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, Interval(2.)/x1).eval(m, 10.)) == 0.2);

      // ======> VectorVar
      CHECK(-IntervalVector({-5.,-6.}) == Vector({5.,6.}));
      
      //.def("__pos__",  {}(const VectorVar& e1);
      CHECK(AnalyticFunction({v1}, +v1).eval(m, Vector({5.,6.})) == Vector({5.,6.}));
      //.def("__add__",  {}(const VectorVar& e1, const VectorVar& e2);
      CHECK(AnalyticFunction({v1,v2}, v1+v2).eval(m, Vector({5.,6.}),Vector({2.,3.})) == Vector({7.,9.}));
      //.def("__add__",  {}(const VectorVar& e1, const IntervalVector& e2);
      CHECK(AnalyticFunction({v1}, v1+IntervalVector({2,3})).eval(m, Vector({5.,6.})) == IntervalVector({7.,9.}));
      //.def("__radd__", {}(const VectorVar& e1, const IntervalVector& e2);
      CHECK(AnalyticFunction({v1}, IntervalVector({2,3})+v1).eval(m, Vector({5.,6.})) == IntervalVector({7.,9.}));
      //.def("__neg__",  {}(const VectorVar& e1);
      CHECK(AnalyticFunction({v1}, -v1).eval(m, Vector({5.,6.})) == -Vector({5.,6.}));
      //.def("__sub__",  {}(const VectorVar& e1, const VectorVar& e2);
      CHECK(AnalyticFunction({v1,v2}, v1-v2).eval(m, Vector({5.,6.}),Vector({2.,3.})) == Vector({3.,3.}));
      //.def("__sub__",  {}(const VectorVar& e1, const IntervalVector& e2);
      CHECK(AnalyticFunction({v1}, v1-IntervalVector({2,3})).eval(m, Vector({5.,6.})) == IntervalVector({3.,3.}));
      //.def("__rsub__", {}(const VectorVar& e1, const IntervalVector& e2);
      CHECK(AnalyticFunction({v1}, IntervalVector({2,3})-v1).eval(m, Vector({5.,6.})) == IntervalVector({-3.,-3.}));

      // ======> ScalarExpr
      
      //.def("__pos__",  {}(const ScalarExpr& e1);
      CHECK(Approx(AnalyticFunction({x1}, +cos(x1)).eval(m, Interval(0.))) == Interval(1.));
      //.def(py::self + py::self);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)+cos(x1)).eval(m, Interval(0.))) == Interval(2.));
      //.def("__add__",  {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)+x1).eval(m, PI)) == PI-1);
      //.def("__radd__", {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, x1+cos(x1)).eval(m, PI)) == PI-1);
      //.def("__add__",  {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)+Interval(10.)).eval(m, PI)) == Interval(9));
      //.def("__radd__", {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, 10+cos(x1)).eval(m, PI)) == Interval(9));
      //.def(- py::self);
      CHECK(Approx(AnalyticFunction({x1}, -cos(x1)).eval(m, Interval(0.))) == Interval(-1.));
      //.def(py::self - py::self);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)-cos(x1)).eval(m, Interval(0.))) == Interval(0.));
      //.def("__sub__",  {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)-x1).eval(m, PI)) == -PI-1);
      //.def("__rsub__", {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, x1-cos(x1)).eval(m, PI)) == PI+1);
      //.def("__sub__",  {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)-Interval(10.)).eval(m, PI)) == -Interval(11));
      //.def("__rsub__", {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, 10-cos(x1)).eval(m, PI)) == Interval(11));
      //.def(py::self * py::self);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)*cos(x1)).eval(m, Interval(0.))) == Interval(1.));
      //.def("__mul__",  {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)*x1).eval(m, PI)) == -1*PI);
      //.def("__rmul__", {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, x1*cos(x1)).eval(m, PI)) == -1*PI);
      //.def("__mul__",  {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)*Interval(10.)).eval(m, PI),1e-9) == -Interval(10));
      //.def("__rmul__", {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, Interval(10.)*cos(x1)).eval(m, PI),1e-9) == -10);
      //.def("__mul__",  {}(const ScalarExpr& e1, const VectorExpr& e2);
      CHECK(Approx(AnalyticFunction({v1,v2}, cos(v1[0])*(v2+v2)).eval(m, Vector({PI,-1}),Vector({2,3})),1e-9) == IntervalVector({-4,-6}));
      //.def("__truediv__",  {}(const ScalarExpr& e1, const ScalarExpr& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)/cos(x1)).eval(m, Interval(0.))) == Interval(1.));
      //.def("__truediv__",  {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)/x1).eval(m, PI)) == -1/PI);
      //.def("__rtruediv__", {}(const ScalarExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, x1/cos(x1)).eval(m, PI)) == -PI);
      //.def("__truediv__",  {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, cos(x1)/Interval(4.)).eval(m, PI)) == -1./4);
      //.def("__rtruediv__", {}(const ScalarExpr& e1, const Interval& e2);
      CHECK(Approx(AnalyticFunction({x1}, 4./cos(x1)).eval(m, PI)) == -4);

      // ======> VectorExpr

      //.def("__pos__",  {}(const VectorExpr& e1);
      CHECK(Approx(AnalyticFunction({v1}, +(v1+v1)).eval(m, IntervalVector({{0.},{-oo,5}}))) == 
        (m == EvalMode::CENTERED ? IntervalVector({{0.},{-oo,oo}}) : IntervalVector({{0.},{-oo,10}})));
      //.def(py::self + py::self);
      CHECK(Approx(AnalyticFunction({v1}, v1+v1).eval(m, IntervalVector({{0.},{-oo,5}}))) == 
        (m == EvalMode::CENTERED ? IntervalVector({{0.},{-oo,oo}}) : IntervalVector({{0.},{-oo,10}})));
      //.def("__radd__", {}(const VectorExpr& e1, const VectorVar& e2);
      CHECK(Approx(AnalyticFunction({v1}, (v1+v1)+v1).eval(m, IntervalVector({{0.},{-oo,5}}))) == 
        (m == EvalMode::CENTERED ? IntervalVector({{0.},{-oo,oo}}) : IntervalVector({{0.},{-oo,15}})));
      //.def("__radd__", {}(const VectorExpr& e1, const IntervalVector& e2);
      CHECK(Approx(AnalyticFunction({v1}, v1+(v1+v1)).eval(m, IntervalVector({{0.},{-oo,5}}))) == 
        (m == EvalMode::CENTERED ? IntervalVector({{0.},{-oo,oo}}) : IntervalVector({{0.},{-oo,15}})));
      //.def(- py::self);
      CHECK(Approx(AnalyticFunction({v1}, -(v1+v1)).eval(m, IntervalVector({{0.},{-oo,5}}))) == 
        (m == EvalMode::CENTERED ? IntervalVector({{0.},{-oo,oo}}) : IntervalVector({{0.},{-10,oo}})));
      //.def(py::self - py::self);
      CHECK(Approx(AnalyticFunction({v1,v2}, (v1-v2)).eval(m, IntervalVector({2,3}),Vector({1,5}))) == IntervalVector({1,-2}));
      //.def("__sub__",  {}(const VectorExpr& e1, const VectorVar& e2);
      CHECK(Approx(AnalyticFunction({v1,v2}, (v1-v2)-v1).eval(m, IntervalVector({2,3}),Vector({1,5}))) == IntervalVector({-1,-5}));
      //.def("__rsub__", {}(const VectorExpr& e1, const VectorVar& e2);
      CHECK(Approx(AnalyticFunction({v1,v2}, v2-(v1-v2)).eval(m, IntervalVector({2,3}),Vector({1,5}))) == IntervalVector({0,7}));
      //.def("__sub__",  {}(const VectorExpr& e1, const IntervalVector& e2);
      CHECK(Approx(AnalyticFunction({v1,v2}, (v1-v2)-IntervalVector({2,3})).eval(m, IntervalVector({2,3}),Vector({1,5}))) == IntervalVector({-1,-5}));
      //.def("__rsub__", {}(const VectorExpr& e1, const IntervalVector& e2);
      CHECK(Approx(AnalyticFunction({v1,v2}, Vector({1,5})-(v1-v2)).eval(m, IntervalVector({2,3}),Vector({1,5}))) == IntervalVector({0,7}));
      //.def("__rmul__", {}(const VectorExpr& e1, const ScalarExpr& e2);
      CHECK(Approx(AnalyticFunction({v1,v2}, cos(v1[0])*(v2+v2)).eval(m, Vector({PI,-1}),Vector({2,3})),1e-9) == IntervalVector({-4,-6}));
      //.def("__rmul__", {}(const VectorExpr& e1, const ScalarVar& e2);
      CHECK(Approx(AnalyticFunction({x1}, x1*vec(3*x1,2*x1)).eval(m, 3),1e-9) == IntervalVector({27,18}));
    }
  }

  {
    VectorVar x(2);
    AnalyticFunction f({x}, x[0]*(x[0]+x[1])+sqr(x[1]));
    CHECK(f.diff(Vector({2,3}))(0,0) == 7);
    CHECK(f.diff(Vector({2,3}))(0,1) == 8);
  }

  { // int values
    ScalarVar x, y;
    AnalyticFunction f({x,y}, x*(x+y)+sqr(y));
    CHECK(f.diff(2,3)(0,0) == 7);
    CHECK(f.diff(2,3)(0,1) == 8);
  }

  { // double values
    ScalarVar x, y;
    AnalyticFunction f({x,y}, x*(x+y)+sqr(y));
    CHECK(f.diff(2.,3.)(0,0) == 7);
    CHECK(f.diff(2.,3.)(0,1) == 8);
  }

  { // Interval values
    ScalarVar x, y;
    AnalyticFunction f({x,y}, x*(x+y)+sqr(y));
    CHECK(f.diff(Interval(2.),Interval(3.))(0,0) == 7);
    CHECK(f.diff(Interval(2.),Interval(3.))(0,1) == 8);
  }

  {
    ScalarVar x;
    AnalyticFunction f({x}, x-x);
    CHECK(f.eval(EvalMode::NATURAL,Interval(-1,1)) == Interval(-2,2));
    CHECK(f.eval(EvalMode::CENTERED,Interval(-1,1)) == Interval(0));
    CHECK(f.eval(Interval(-1,1)) == Interval(0));
  }

  {
    // Scalar outputs
    {
      AnalyticFunction f1({}, (int)3);
      CHECK(f1.eval() == Interval(3));

      AnalyticFunction f2({}, (double)3.);
      CHECK(f2.eval() == Interval(3));

      AnalyticFunction f3({}, Interval(3.));
      CHECK(f3.eval() == Interval(3));

      ScalarVar x;
      AnalyticFunction f4({x}, x*x);
      CHECK(f4.eval(2.) == Interval(4));
    }

    // Vectorial outputs
    {
      AnalyticFunction f1({}, { (int)3 });
      CHECK(f1.output_shape()==std::pair<Index,Index>(1,1));
      CHECK(f1.eval() == IntervalVector({3}));

      AnalyticFunction f2({}, { (double)3. });
      CHECK(f2.eval() == IntervalVector({3}));

      AnalyticFunction f3({}, { Interval(3.) });
      CHECK(f3.eval() == IntervalVector({3}));

      ScalarVar x;
      AnalyticFunction f4({x}, { x*x });
      CHECK(f4.eval(2.) == IntervalVector({4}));

      AnalyticFunction f_2args({x}, { x*x,x*x });
      CHECK(f_2args.eval(1.) == IntervalVector::constant(2,{1}));
      CHECK(f_2args.output_shape()==std::pair<Index,Index>(2,1));
      AnalyticFunction f_3args({x}, { x,x*x,1 });
      CHECK(f_3args.eval(1.) == IntervalVector::constant(3,{1}));
      AnalyticFunction f_4args({x}, { x,x*x,1,x });
      CHECK(f_4args.eval(1.) == IntervalVector::constant(4,{1}));
      AnalyticFunction f_5args({x}, { x,x*x,1,x,x });
      CHECK(f_5args.eval(1.) == IntervalVector::constant(5,{1}));
      AnalyticFunction f_6args({x}, { x,x*x,1,x,x,1*x });
      CHECK(f_6args.output_shape()==std::pair<Index,Index>(6,1));
      CHECK(f_6args.eval(1.) == IntervalVector::constant(6,{1}));
      AnalyticFunction f_7args({x}, { x,x*x,1,x,x,1*x,x*x });
      CHECK(f_7args.eval(1.) == IntervalVector::constant(7,{1}));
      AnalyticFunction f_8args({x}, { x,x*x,1,x,x,1*x,x*x,1 });
      CHECK(f_8args.eval(1.) == IntervalVector::constant(8,{1}));
      AnalyticFunction f_9args({x}, { x,x*x,1,x,x,1*x,x*x,1,x });
      CHECK(f_9args.eval(1.) == IntervalVector::constant(9,{1}));
      AnalyticFunction f_10args({x}, { x,x*x,1,x,x,1*x,x*x,1,x,1*x });
      CHECK(f_10args.output_shape()==std::pair<Index,Index>(10,1));
      CHECK(f_10args.eval(1.) == IntervalVector::constant(10,{1}));
    }
  }

  // Subvector on variables
  {
    VectorVar p(2);
    VectorVar x(4);
    AnalyticFunction f({p}, p[0]*p[1]);
    AnalyticFunction g({x}, f(x.subvector(0,1)) + f(x.subvector(2,3)));
    CHECK(g.output_shape()==std::pair<Index,Index>(1,1));

    IntervalVector a(4);

    a = IntervalVector({1,2,3,4});
    CHECK(g.eval(EvalMode::NATURAL,a) == 14);
    CHECK(g.eval(EvalMode::CENTERED,a) == 14);
    CHECK(g.eval(a) == 14);

    a = IntervalVector({0,2,5,4});
    CHECK(g.eval(EvalMode::NATURAL,a) == 20);
    CHECK(g.eval(EvalMode::CENTERED,a) == 20);
    CHECK(g.eval(a) == 20);
  }

  // Sign, floor, ceil, min, max
  {
    ScalarVar x1, x2;

    {
      AnalyticFunction f({x1,x2}, 2*max(x1,x2+1));
      CHECK(f.eval(0.,1.) == 4.);
      CHECK(f.eval(2.,1.) == 4.);
      CHECK(f.eval(3.,1.) == 6.);
    }

    {
      AnalyticFunction f({x1,x2}, 2*min(x1,x2+1));
      CHECK(f.eval(0.,1.) == 0.);
      CHECK(f.eval(2.,1.) == 4.);
      CHECK(f.eval(3.,1.) == 4.);
    }

    {
      AnalyticFunction f({x1}, 2*sign(x1+1));
      CHECK(f.eval(0.) == 2.);
#if CODAC_GAOL_GUARDS
      // Codac's sign, kept with GAOL 4 (WITH_IBEX): a sign of 0 is any of [-1,1]
      CHECK(sign(Interval::zero()) == Interval(-1,1));
      CHECK(sign(Interval(-0,0)) == Interval(-1,1));
      CHECK(f.eval(-1.) == Interval(-2,2));
#else
      // The sign of IEEE 1788, which Codac takes from GAOL v5: sign(0) = 0
      CHECK(sign(Interval::zero()) == 0.);
      CHECK(sign(Interval(-0,0)) == 0.);
      CHECK(sign(Interval(0,5)) == Interval(0,1));
      CHECK(sign(Interval(-5,5)) == Interval(-1,1));
      CHECK(f.eval(-1.) == 0.);
#endif
      CHECK(f.eval(-2.) == -2.);
    }

    {
      AnalyticFunction f({x1}, 2*floor(x1));
      CHECK(f.eval(0.) == 0.);
      CHECK(f.eval(1.5) == 2.);
      CHECK(f.eval(-1.5) == -4.);
    }

    {
      AnalyticFunction f({x1}, 2*ceil(x1));
      CHECK(f.eval(0.) == 0.);
      CHECK(f.eval(1.5) == 4.);
      CHECK(f.eval(-1.5) == -2.);
    }
  }

  // Issue #201 (in Python originally)
  {
    // Input argument is a list instead of a Vector
    VectorVar x1(2);
    AnalyticFunction f({x1}, 2.*x1);
    // assumed to not be possible in C++: CHECK(f.eval({2,3}) == IntervalVector({{4},{6}}));
  }

  {
    Matrix I({{0,2},{-1,0}});
    VectorVar x(2);
    AnalyticFunction f({x}, I*x);
    CHECK(f.output_shape()==std::pair<Index,Index>(2,1));
    CHECK(f.eval(IntervalVector({{0,1},{2,3}})) == IntervalVector({{4,6},{-1,0}}));
  }

  {
    Matrix I({{1,0},{0,1}});
    VectorVar x(2);
    AnalyticFunction f({x}, I*I*x);
    CHECK(f.eval(IntervalVector({{-1,1},{2,3}})) == IntervalVector({{-1,1},{2,3}}));
  }

  {
    MatrixVar A(2,2);
    VectorVar x(2);
    AnalyticFunction h({A}, A*A);
    CHECK(h.output_shape()==std::pair<Index,Index>(2,2));
    AnalyticFunction f({x,A}, h(A)*x);
    CHECK(f.output_shape()==std::pair<Index,Index>(2,1));
    AnalyticFunction g({x}, f(x,Matrix({{0,2},{-1,0}})));
    CHECK(g.eval(IntervalVector({{-1,1},{2,3}})) == IntervalVector({{-2,2},{-6,-4}}));
  }

  {
    MatrixVar A(2,2);
    AnalyticFunction f_det({A}, A(0,0)*A(1,1)-A(1,0)*A(0,1));
    CHECK(f_det.eval(Matrix({{1,2},{3,4}})) == -2);
    CHECK(f_det.eval(IntervalMatrix({{{0,1},{1,2}},{{2,3},{3,4}}})) == Interval(-6,2));
  }

  {
    auto f = create_f();
    CHECK(Approx(f.eval(PI)) == -PI);
  }

  {
    ScalarVar x;
    AnalyticFunction f({x},sqrt(x));
    CHECK(Interval(0.).is_subset({0,oo}));
    CHECK(Interval(0.,10.).is_subset({0,oo}));
    CHECK(Approx(f.eval(EvalMode::NATURAL, 0.)) == 0.);
    CHECK(Approx(f.eval(EvalMode::NATURAL, 1e-10),1e-3) == 0.);
    // Cannot compute in pure centered form due to the
    // definition domain of the derivative of sqrt:
    CHECK(f.eval(EvalMode::CENTERED, 0.).is_empty());
    CHECK(Approx(f.eval(EvalMode::CENTERED, 1e-10),1e-3) == 0.);
    CHECK(Approx(f.eval(0.)) == 0.);
    CHECK(Approx(f.eval(1e-10),1e-3) == 0.);
  }

  {
    VectorVar x1(2),x2(2),x3(2);
    AnalyticFunction f({x1,x2,x3}, mat(+x1,-x2,2*x3));
    CHECK(f.output_shape()==std::pair<Index,Index>(2,3));
    CHECK(f.eval(EvalMode::NATURAL, Vector({1,2}),Vector({-1,8}),IntervalVector({{-1,1},{2,oo}}))
      == IntervalMatrix({{1,1,{-2,2}},{2,-8,{4,oo}}}));
  }

  {
    VectorVar x1(2);
    AnalyticFunction f({x1}, det(mat(+x1,2.0*x1)));
    CHECK(Approx(f.eval(EvalMode::NATURAL,IntervalVector({{0.9,1.1},{0.4,0.5}})),1e-9) == Interval(-0.38,0.38));
    CHECK(Approx(f.eval(EvalMode::CENTERED,IntervalVector({{0.9,1.1},{0.4,0.5}})),1e-9) == Interval(-0.04,0.04));
  }

  {
    MatrixVar m1(2,3);
    MatrixVar m2(3,2);
    AnalyticFunction f({m1,m2}, m1*m2-m1*m2);
    CHECK(f.output_shape()==std::pair<Index,Index>(2,2));
    CHECK(Approx(f.eval(EvalMode::NATURAL,
		 Matrix({{1.0,0.0,1.0},{0.0,1.0,0.0}}),
		  IntervalMatrix({{{-0.2,0.2},{-0.1,0.1}},
				  {{0.2,0.4},{-0.4,-0.1}},
				  {{1.0,2.0},{-0.2,-0.1}}}) ),1e-9)
		== IntervalMatrix({{{-1.4,1.4},{-0.3,0.3}},
				   {{-0.2,0.2},{-0.3,0.3}}}));
    CHECK(Approx(f.eval(EvalMode::CENTERED,
		 Matrix({{1.0,0.0,1.0},{0.0,1.0,0.0}}),
		  IntervalMatrix({{{-0.2,0.2},{-0.1,0.1}},
				  {{0.2,0.4},{-0.4,-0.1}},
				  {{1.0,2.0},{-0.2,-0.1}}}) ),1e-9)
		== Matrix({{0,0}, {0,0}}));
  }

  {
    MatrixVar m(2,2);
    AnalyticFunction f({m}, m*transpose(m));
    CHECK(f.output_shape()==std::pair<Index,Index>(2,2));
    ScalarVar theta;
    AnalyticFunction g({theta}, flatten(f(mat(vec(cos(theta),sin(theta)),
				vec(-sin(theta),cos(theta))))));
    Interval a = Interval(0.3,0.4);
    Interval v1 = cos(a)*cos(a)+sin(a)*sin(a);
    Interval v2 = cos(a)*sin(a)-cos(a)*sin(a);
    CHECK(Approx(g.eval(EvalMode::NATURAL,a),1e-9)==
		IntervalVector({ v1,v2,v2,v1 }));
    Interval v3 = 1.0 + 2*(cos(a)*sin(a)-cos(a)*sin(a))*(a-a.mid());
    Interval v4 = (cos(a)*cos(a)-cos(a)*cos(a)+sin(a)*sin(a)-sin(a)*sin(a))
		*(a-a.mid());
    CHECK(Approx(g.eval(EvalMode::CENTERED,a),1e-9) ==
		IntervalVector({ v3,v4,v4,v3 }));
  }

  {
    ScalarVar x;
    AnalyticFunction f({x}, extend(x*(1-sqrt(x)),x));
    CHECK(f.eval(Interval(1.0,4.0)) == Interval(-4.0,0.0));
    CHECK(f.eval(Interval(-4.0,-1.0)) == Interval(-4.0,-1.0));
    CHECK(f.eval(Interval(0.0,4.0)) == Interval(-4.0,4.0));
    CHECK(f.eval(Interval(0.0)) == Interval(0.0));
  }

  // Issue #235
  {
    // (Compilation test only)
    ScalarVar x;
    AnalyticFunction f1 { {x}, vec(x+x, 1.) };
    AnalyticFunction f2 { {x}, { x+x, 1. } };
  }
}

TEST_CASE("AnalyticFunction - matrix component")
{
  for(Index rows : {2,3})
  {
    Index cols = rows == 2 ? 3 : 2;
    MatrixVar A(rows,cols);
    IntervalMatrix x(rows,cols);

    for(Index j = 0 ; j < cols ; j++)
      for(Index i = 0 ; i < rows ; i++)
        x(i,j) = Interval(0,2.*(i+j*rows+1));

    for(Index j = 0 ; j < cols ; j++)
      for(Index i = 0 ; i < rows ; i++)
      {
        AnalyticFunction f({A}, A(i,j));
        auto d = IntervalMatrix::zero(1,x.size());
        d(0,i+j*rows) = 1.;

        CHECK(f.eval(EvalMode::NATURAL,x) == x(i,j));
        CHECK(f.eval(EvalMode::CENTERED,x) == x(i,j));
        CHECK(f.eval(x) == x(i,j));
        REQUIRE(f.diff(x) == d);
      }
  }
}

TEST_CASE("AnalyticFunction - invalid matrix input shape")
{
  MatrixVar m(2,3);
  AnalyticFunction f({m}, m(0,0));
  IntervalMatrix x = IntervalMatrix::Constant(3,2,Interval(-10,10));

  // Same number of coefficients, different matrix shape.
  CHECK_THROWS_AS(f.eval(EvalMode::NATURAL,x), std::invalid_argument);
}

TEST_CASE("Inverse hyperbolic analytic operators")
{
  ScalarVar x;
  AnalyticFunction f1({x}, acosh(x));
  AnalyticFunction f2({x}, asinh(x));
  AnalyticFunction f3({x}, atanh(x));
  Interval a(2,3), b(-2,3), c(-0.5,0.5);

  // Forward evaluation and differentiation
  CHECK(Approx(f1.eval(EvalMode::NATURAL,a)) == Interval(std::acosh(2.),std::acosh(3.)));
  CHECK(Approx(f2.eval(EvalMode::NATURAL,b)) == Interval(std::asinh(-2.),std::asinh(3.)));
  CHECK(Approx(f3.eval(EvalMode::NATURAL,c)) == Interval(std::atanh(-0.5),std::atanh(0.5)));
  CHECK(Approx(f1.eval(EvalMode::CENTERED,a)) == std::acosh(2.5)+Interval(-0.5,0.5)/std::sqrt(3.));
  CHECK(Approx(f2.eval(EvalMode::CENTERED,b)) == std::asinh(0.5)+Interval(-2.5,2.5));
  CHECK(Approx(f3.eval(EvalMode::CENTERED,c)) == Interval(-2./3.,2./3.));
  CHECK(Approx(f1.diff(a)(0,0)) == Interval(1./std::sqrt(8.),1./std::sqrt(3.)));
  CHECK(Approx(f2.diff(b)(0,0)) == Interval(1./std::sqrt(10.),1.));
  CHECK(Approx(f3.diff(c)(0,0)) == Interval(1,4./3.));

  // Domain boundaries and empty intervals
  CHECK(Approx(f1.eval(Interval(0,2))) == Interval(0,std::acosh(2.)));
  CHECK(f1.eval(Interval(0,0.5)).is_empty());
  CHECK(Approx(f1.eval(Interval(1))) == Interval(0));
  CHECK(f3.eval(Interval(-1)).is_empty());
  CHECK(f3.eval(Interval(1)).is_empty());
  CHECK(Approx(f3.eval(Interval(-2,0))) == Interval(-oo,0));
  CHECK(Approx(f3.eval(Interval(0,2))) == Interval(0,oo));
  CHECK(f3.eval(Interval(-2,2)) == Interval());
  CHECK(AcoshOp::fwd(Interval::empty()).is_empty());
  CHECK(AsinhOp::fwd(Interval::empty()).is_empty());
  CHECK(AtanhOp::fwd(Interval::empty()).is_empty());

  // Backward evaluation
  a = b = c = Interval();
  AcoshOp::bwd(Interval(-1,1),a);
  AsinhOp::bwd(Interval(-1,1),b);
  AtanhOp::bwd(Interval(-1,1),c);
  CHECK(Approx(a) == Interval(1,std::cosh(1.)));
  CHECK(Approx(b) == Interval(std::sinh(-1.),std::sinh(1.)));
  CHECK(Approx(c) == Interval(std::tanh(-1.),std::tanh(1.)));
  AcoshOp::bwd(Interval(-2,-1),a);
  AsinhOp::bwd(Interval::empty(),b);
  CHECK(a.is_empty());
  CHECK(b.is_empty());
  for(double v : {-1.,1.})
  {
    c = Interval(v);
    AtanhOp::bwd(Interval(),c);
    CHECK(c.is_empty());
  }

  VectorVar p(1);
  CtcInverse<Interval> ctc(AnalyticFunction({p},acosh(p[0])),Interval(0,1));
  IntervalVector box({{0,4}});
  ctc.contract(box);
  CHECK(Approx(box[0]) == Interval(1,std::cosh(1.)));
}
