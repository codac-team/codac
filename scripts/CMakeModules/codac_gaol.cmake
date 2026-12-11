# ==================================================================
#  Codac - cmake module for GAOL, the interval arithmetic library
# ==================================================================
#
# codac2::Interval derives from gaol::interval (see
# src/core/domains/interval/codac2_Interval.h). GAOL is written by Frederic
# Goualard (https://frederic.goualard.net, https://github.com/goualard-f/GAOL)
# and distributed under the GNU LGPL v2.
#
# Codac reaches GAOL through IBEX (https://github.com/ibex-team/ibex-lib),
# which bundles a GAOL 4: the top-level CMakeLists.txt finds IBEX with
# find_package(IBEX) and sets it up with ibex_init_common(), which adds the flags
# of interval arithmetic to CMAKE_CXX_FLAGS (without them, the compiler is free
# to evaluate a floating-point expression at compile time in the rounding mode
# to nearest, or to contract it, and a bound computed that way no longer
# encloses anything).
#
# The Codac libraries link GAOL PUBLIC through Codac::gaol, an imported target
# which names Ibex::ibex (codac_gaol_from_ibex()), rather than through
# Ibex::ibex itself, and so do the users of the installed Codac:
# codac-config.cmake defines Codac::gaol again for them
# (codac_gaol_config_snippet()), and codac.pc names IBEX as it did
# (codac_gaol_pkg_config()). They get the flags of interval arithmetic as they
# did, from the ibex_init_common() their projects call after
# find_package(CODAC). Where GAOL comes from is then decided in this file alone.
#
# Origin
# ------
# What follows comes from IBEX (https://github.com/ibex-team/ibex-lib, GNU
# LGPL v3):
#
#  - codac_gaol_config_snippet() does, for Codac, what
#    create_target_import_and_export() of cmake.utils/IbexUtils.cmake (Cyril
#    Bouvier) does for IBEX: the lines that define the imported target of GAOL
#    again for a consumer of the installed library.


################################################################################
# codac_gaol_from_ibex()
################################################################################
#
# Codac::gaol for the GAOL 4 of IBEX, after the top-level CMakeLists.txt has run
# find_package(IBEX) and ibex_init_common() (ibex_init_common() sets variables
# in the scope it is called from, and cannot be called from a function here).
# Codac::gaol names Ibex::ibex, which brings GAOL, mathlib and their flags
# (Ibex::gaol carries -frounding-math).
#
# Sets CODAC_GAOL_FROM to "ibex" in the caller's scope, and
# CODAC_INTERVAL_CXX_FLAGS to nothing. What ibex_init_common() appends to
# CMAKE_CXX_FLAGS (the IEEE 754 flags of the IBEX of Fabrice Le Bars, for
# instance) is not handed over to the users of the installed Codac through
# CODAC_CXX_FLAGS, which stays empty: their projects, the examples and
# test_codac among them, call ibex_init_common() after find_package(CODAC) --
# IBEX's own, which the find_package(IBEX) of codac-config.cmake defines -- and
# it puts those flags on their command line already. Given twice there,
# -D__STDC_IEC_559__=1 makes GCC warn that __STDC_IEC_559__ is redefined, in
# every file such a project compiles.
function(codac_gaol_from_ibex)
  add_library(Codac::gaol INTERFACE IMPORTED)
  set_target_properties(Codac::gaol PROPERTIES INTERFACE_LINK_LIBRARIES Ibex::ibex)
  set(CODAC_GAOL_FROM ibex PARENT_SCOPE)
  set(CODAC_INTERVAL_CXX_FLAGS "" PARENT_SCOPE)
endfunction()


################################################################################
# codac_gaol_pkg_config(<cflags_var> <requires_var> <libs_var>)
################################################################################
#
# Returns what codac.pc says of GAOL (src/CMakeLists.txt), which cannot link a
# target: for the GAOL of IBEX, "Requires: ibex" and -I${includedir}/ibex, as
# codac.pc said before Codac::gaol; nothing for <libs_var>, which IBEX's ibex.pc
# gives.
function(codac_gaol_pkg_config cflags_var requires_var libs_var)

  set(_cflags "")
  set(_requires "")
  set(_libs "")

  if(CODAC_GAOL_FROM STREQUAL "ibex")
    set(_cflags "-I\${includedir}/ibex")
    set(_requires "ibex")
  endif()

  set(${cflags_var} "${_cflags}" PARENT_SCOPE)
  set(${requires_var} "${_requires}" PARENT_SCOPE)
  set(${libs_var} "${_libs}" PARENT_SCOPE)
endfunction()


################################################################################
# codac_gaol_config_snippet(<outvar>)
################################################################################
#
# Returns the lines of codac-config.cmake that define Codac::gaol for a consumer
# of the installed Codac, which CODAC_LIBRARIES names -- the counterpart of the
# ibex-config-gaol.cmake and ibex-config-ultim.cmake files that
# create_target_import_and_export() writes for IBEX: for the GAOL of IBEX,
# find_package(IBEX), as codac-config.cmake did before Codac::gaol, where IBEX
# was found.
function(codac_gaol_config_snippet outvar)

  if(CODAC_GAOL_FROM STREQUAL "ibex")
    set(_find "find_package(IBEX REQUIRED HINTS \"${IBEX_DIR}\")")
    set(_properties "INTERFACE_LINK_LIBRARIES Ibex::ibex")
  endif()

  set(${outvar} "
    # GAOL, the interval arithmetic library Codac is built upon, with the flags
    # of interval arithmetic, as Codac::gaol, which CODAC_LIBRARIES names
    ${_find}
    if(NOT TARGET Codac::gaol)
      add_library(Codac::gaol INTERFACE IMPORTED)
      set_target_properties(Codac::gaol PROPERTIES
                            ${_properties})
    endif()
" PARENT_SCOPE)
endfunction()
