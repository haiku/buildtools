/* Definitions for 64-bit little-endian PowerPC running Haiku
   Copyright (C) 2026 Free Software Foundation, Inc.
   Copyright (C) 2026 Ben Yamashita

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 3, or (at your option)
any later version.

GCC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GCC; see the file COPYING3.  If not see
<http://www.gnu.org/licenses/>.  */

/* This is included after rs6000/freebsd64.h, which supplies the generic
   64-bit ELF definitions (TOC sections, code model, ELFv2 selection through
   rs6000_linux64_override_options).  Only the Haiku specifics follow.  */

/* POWER9 is the baseline: Haiku uses the radix MMU and hardware IEEE
   128-bit floating point.  */
#undef  PROCESSOR_DEFAULT64
#define PROCESSOR_DEFAULT64 PROCESSOR_POWER9

/* long double is IEEE 128-bit, as on the other 64-bit Haiku ports.  */
#undef  RS6000_DEFAULT_LONG_DOUBLE_SIZE
#define RS6000_DEFAULT_LONG_DOUBLE_SIZE 128
#undef  TARGET_IEEEQUAD_DEFAULT
#define TARGET_IEEEQUAD_DEFAULT 1

/* Needed for the IEEE 128-bit type to exist at all; rs6000.h leaves it off
   for everything but Linux.  */
#undef  TARGET_FLOAT128_ENABLE_TYPE
#define TARGET_FLOAT128_ENABLE_TYPE 1

/* libroot has the long double functions under their standard names only.  */
#undef  TARGET_IEEE128_LIBM_NAMES
#define TARGET_IEEE128_LIBM_NAMES 0

#undef  RS6000_ABI_NAME
#define RS6000_ABI_NAME "haiku"

/* __POWERPC__ is deliberately not defined: Haiku sources use it for the
   32-bit big-endian port.  */
#undef TARGET_OS_CPP_BUILTINS
#define TARGET_OS_CPP_BUILTINS()					\
  do									\
    {									\
	builtin_define ("__HAIKU__");					\
	builtin_define ("__powerpc__");					\
	builtin_define ("__PPC64__");					\
	builtin_define ("__powerpc64__");				\
	builtin_define ("__STDC_ISO_10646__=201103L");			\
	builtin_assert ("system=haiku");				\
	builtin_assert ("cpu=powerpc64");				\
	builtin_assert ("machine=powerpc64");				\
    }									\
  while (0)

/* Provide a LINK_SPEC appropriate for Haiku.  Here we provide support
   for the special GCC options -static and -shared, which allow us to
   link things in one of these three modes by applying the appropriate
   combinations of options at link-time.  */

#undef	LINK_SPEC
#define LINK_SPEC "-m elf64lppchaiku %{!r:-shared} %{nostart:-e 0} %{shared:-e 0} %{!shared: %{!nostart: -no-undefined}}"

/* haiku.h replaced the sysv4.h version, which is what would have picked the
   ABI.  Start from the TOC based ABI; SUBSUBTARGET_OVERRIDE_OPTIONS then
   switches to ELFv2 and the medium code model.  */
#undef SUBTARGET_OVERRIDE_OPTIONS
#define SUBTARGET_OVERRIDE_OPTIONS					\
 do {									\
	if (rs6000_abi_name == NULL)					\
	  rs6000_abi_name = RS6000_ABI_NAME;				\
	rs6000_current_abi = ABI_AIX;					\
	rs6000_sdata = SDATA_NONE;					\
	rs6000_sdata_name = "none";					\
	haiku_override_options ();					\
   }									\
 while (0)
