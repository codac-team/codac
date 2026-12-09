# ==================================================================
#  Codac - cmake configuration file
# ==================================================================

# Finding Catch2

option(ENABLE_FIND_PACKAGE_CATCH2 "ENABLE_FIND_PACKAGE_CATCH2" ON)
if(ENABLE_FIND_PACKAGE_CATCH2)
  find_package(Catch2 3.0.0 QUIET) # Use Catch2_DIR or CMAKE_PREFIX_PATH to specify a custom Catch2 installation path...
endif()
if(Catch2_FOUND)
  message(STATUS "Found Catch2 version ${Catch2_VERSION} in ${Catch2_DIR}")
else()
  message(STATUS "Attempt to install Catch2 automatically...")
  FetchContent_Declare(Catch2 URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.6.0.zip)
  #FetchContent_Declare(Catch2 URL ${CMAKE_CURRENT_SOURCE_DIR}/../3rd/Catch2-3.6.0.zip) # If needed to be self-contained...
  FetchContent_MakeAvailable(Catch2)
endif()
# Adds Catch2::Catch2WithMain

list(APPEND SRC_TESTS # listing files without extension

  # 3rd

  # Core

  core/3rd/codac2_tests_eigen

  core/actions/codac2_tests_OctaSym

  core/contractors/codac2_tests_CtcAction
  core/contractors/codac2_tests_CtcCartProd
  core/contractors/codac2_tests_CtcCtcBoundary
  core/contractors/codac2_tests_CtcDeriv
  core/contractors/codac2_tests_CtcEval
  core/contractors/codac2_tests_CtcFixpoint
  core/contractors/codac2_tests_CtcInter
  core/contractors/codac2_tests_CtcInverse
  core/contractors/codac2_tests_CtcInverseNotIn
  core/contractors/codac2_tests_CtcLazy
  core/contractors/codac2_tests_CtcLohner
  core/contractors/codac2_tests_CtcPolygon
  core/contractors/codac2_tests_CtcQInter
  core/contractors/codac2_tests_CtcSegment
  core/contractors/codac2_tests_CtcUnion
  core/contractors/codac2_tests_CtcVisible
  core/contractors/codac2_tests_linear_ctc
  ../doc/manual/manual/contractors/geometric/src
  ../doc/manual/manual/contractors/analytic/src
  ../doc/manual/manual/contractors/set/src
  ../doc/manual/manual/contractors/dynamic/src

  core/domains/codac2_tests_BoolInterval
  core/domains/ellipsoid/codac2_tests_Ellipsoid
  core/domains/interval/codac2_tests_Interval
  core/domains/interval/codac2_tests_Interval_operations
  core/domains/interval/codac2_tests_IntervalMatrix
  core/domains/interval/codac2_tests_IntervalVector
  ../doc/manual/manual/intervals/src
  core/domains/paving/codac2_tests_Paving
  core/domains/zonotope/codac2_tests_Parallelepiped_eval
  core/domains/zonotope/codac2_tests_Parallelepiped
  core/domains/zonotope/codac2_tests_Zonotope
  core/domains/tube/codac2_tests_TDomain
  core/domains/tube/codac2_tests_Slice
  core/domains/tube/codac2_tests_Slice_polygon
  core/domains/tube/codac2_tests_SlicedTube
  core/domains/tube/codac2_tests_SlicedTube_integral
  ../doc/manual/manual/tubes/src

  core/functions/analytic/codac2_tests_AnalyticFunction
  ../doc/manual/manual/functions/analytic/src
  ../doc/manual/manual/functions/differentialinclusions/src

  core/geometry/codac2_tests_ConvexPolygon
  core/geometry/codac2_tests_geometry
  core/geometry/codac2_tests_Polygon
  core/geometry/codac2_tests_Segment
  ../doc/manual/manual/geometry/src

  core/matrices/codac2_tests_arithmetic_add
  core/matrices/codac2_tests_arithmetic_div
  core/matrices/codac2_tests_arithmetic_mul
  core/matrices/codac2_tests_arithmetic_sub
  core/matrices/codac2_tests_cart_prod
  core/matrices/codac2_tests_Matrix
  core/matrices/codac2_tests_Vector
  core/matrices/codac2_tests_hull
  core/matrices/codac2_tests_inversion
  core/matrices/codac2_tests_IntFullPivLU
  core/matrices/codac2_tests_GaussJordan
  ../doc/manual/manual/linear/src

  core/operators/codac2_tests_operators

  core/diffinclusions/codac2_tests_DiffInclusion

  core/peibos/codac2_tests_peibos

  core/separators/codac2_tests_SepCartProd
  core/separators/codac2_tests_SepCtcBoundary
  core/separators/codac2_tests_SepInter
  core/separators/codac2_tests_SepInverse
  core/separators/codac2_tests_SepPolygon
  core/separators/codac2_tests_SepProj
  core/separators/codac2_tests_SepQInter
  core/separators/codac2_tests_SepTest
  core/separators/codac2_tests_SepTransform
  core/separators/codac2_tests_SepUnion
  core/separators/codac2_tests_SepVisible
  
  core/tools/codac2_tests_Approx
  core/tools/codac2_tests_serialization
  core/tools/codac2_tests_transformations
  core/tools/codac2_tests_trunc
  # core/tools/ibex/codac2_tests_ibex is added below, with WITH_IBEX only
  ../doc/manual/manual/tools/src
  
  core/trajectory/codac2_tests_AnalyticTraj
  core/trajectory/codac2_tests_SampledTraj

  graphics/styles/codac2_tests_Color
)

file(COPY
  ${CMAKE_CURRENT_SOURCE_DIR}/core/domains/tube/codac2_tests_predefined_tubes.py
  # Add here other Python files that are not tests but need to be exported to Python package
  # ...
  
  DESTINATION
  ${CMAKE_BINARY_DIR}/python/python_package/codac/tests
)

set(CODAC_LIBRARIES ${PROJECT_NAME}-core ${PROJECT_NAME}-graphics)

option(BUILD_SYMPY_EMBED_TESTS "Build C++ tests that require embedded Python for Sympy" ON)
if(WITH_PYTHON AND DEFINED PYBIND11_FINDPYTHON AND NOT PYBIND11_FINDPYTHON)
  message(STATUS "Disabling Sympy C++ embed tests because PYBIND11_FINDPYTHON=OFF")
  set(BUILD_SYMPY_EMBED_TESTS OFF)
endif()

# Sympy test
if (WITH_PYTHON AND BUILD_SYMPY_EMBED_TESTS)
  list(APPEND SRC_TESTS
    extensions/sympy/codac2_tests_sympy
    ../doc/manual/manual/extensions/sympy/src
  )
endif()

# CAPD test
if (WITH_CAPD)
  list(APPEND SRC_TESTS
    extensions/capd/codac2_tests_capd
    extensions/capd/codac2_tests_peibos_capd
    ../doc/manual/manual/extensions/capd/src
  )
  set(CODAC_LIBRARIES ${CODAC_LIBRARIES} ${PROJECT_NAME}-capd capd::capd)
endif()

# Test of the conversions between Codac and IBEX, with WITH_IBEX only (see the
# top-level CMakeLists.txt): it includes the headers of IBEX, which Codac is
# not built with otherwise (the conversions it tests are only compiled when a
# program includes IBEX before them). IBEX comes with the Codac libraries,
# through Codac::gaol.
if (WITH_IBEX)
  list(APPEND SRC_TESTS
    core/tools/ibex/codac2_tests_ibex
  )
endif()

# IBEX test
#if (WITH_IBEX)
  #find_package(IBEX REQUIRED)
  #ibex_init_common() # IBEX should have installed this function
  #message(STATUS "Found IBEX version ${IBEX_VERSION}")
#endif()

foreach(SRC_TEST ${SRC_TESTS})
  string(REPLACE "/" "_" TEST_NAME ${SRC_TEST})
  string(REPLACE "codac2_tests_" "" TEST_NAME ${TEST_NAME})
  set(TEST_NAME codac2_tests_${TEST_NAME})

  # C++ test
  add_executable(${TEST_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/${SRC_TEST}.cpp)
  set(CODAC_HEADERS_DIR ${CMAKE_CURRENT_BINARY_DIR}/../include)
  target_include_directories(${TEST_NAME} SYSTEM PUBLIC ${CODAC_HEADERS_DIR})
  target_link_libraries(${TEST_NAME} PUBLIC ${CODAC_LIBRARIES} PRIVATE Catch2::Catch2WithMain)

  if(WITH_PYTHON AND SRC_TEST MATCHES "extensions/sympy/")
    target_link_libraries(${TEST_NAME} PRIVATE ${PROJECT_NAME}-sympy pybind11::embed)
  endif()
  add_dependencies(check ${TEST_NAME})
  add_test(NAME ${TEST_NAME}_cpp COMMAND ${TEST_NAME})

  # Python test
  if(WITH_PYTHON)
    add_test(NAME ${TEST_NAME}_py COMMAND ${PYTHON_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/${SRC_TEST}.py)
    if(WITH_IBEX)
      # The C++ tests tell the GAOL Codac is built on from CODAC_GAOL_GUARDS
      # (codac2_Interval.h); the Python ones, which only see the codac module,
      # from this variable, for the functions whose results differ between the
      # two (the sign of 0, see core/functions/analytic/codac2_tests_AnalyticFunction.py)
      set_tests_properties(${TEST_NAME}_py PROPERTIES ENVIRONMENT "CODAC_GAOL_GUARDS=1")
    endif()
  endif()

endforeach()
