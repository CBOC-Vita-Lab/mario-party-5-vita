# Static linking of REL modules.
#   per module M (src/REL/M): compile its sources (the object list of configure.py), partially link them (`ld -r`),
#   rename the entry points ObjectSetup/_prolog/_epilog to pm_<M>_ObjectSetup/... and make every other defined symbol
#   local (`objcopy --keep-global-symbol`), so identically named statics/globals of different modules never collide
#   while undefined references (to the DOL engine) still resolve at the final link.
#   A generated table (port_modules[], include/port/modules.h) maps the ovl_table.h module name to the entry points.
find_program(MP5_LD ld REQUIRED)
find_program(MP5_OBJCOPY objcopy REQUIRED)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(MODGEN ${CMAKE_BINARY_DIR}/modules_gen.cmake)
set(_modargs ${MP5_LINK_MODULES})
if(MP5_MODULES_FILE)
  set(_modargs @${MP5_MODULES_FILE})
endif()
execute_process(COMMAND ${Python3_EXECUTABLE} ${PORTD}/tools/gen_modules.py ${MP5_ROOT} ${MODGEN} ${_modargs}
                RESULT_VARIABLE _rc)
if(NOT _rc EQUAL 0)
  message(FATAL_ERROR "gen_modules.py failed")
endif()
include(${MODGEN})
if(MP5_MODULES_FILE)
  file(STRINGS ${MP5_MODULES_FILE} MP5_LINK_MODULES)
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${MP5_MODULES_FILE} ${MP5_ROOT}/configure.py ${MP5_ROOT}/include/ovl_table.h)

# re-run cmake when tools/port/kr_audit.py adds a kr header
file(GLOB _kr_hdrs CONFIGURE_DEPENDS ${PORTD}/include/port/kr/*.h)
# modfold.ld folds every .data.*/.bss.*/.sdata/.sbss/COMMON of a module into .data/.bss (renamed pm_<M>_data/bss below, so the overlay reset
# clears C++ template/inline statics too); check_module_sections.py then fails the build if any other writable section is left (host and Vita).
set(MP5_MODFOLD_LD ${PORTD}/cmake/modfold.ld)
set(MP5_MODULE_OBJS "")
set(MP5_MODULE_PAIRS "")
foreach(M ${MP5_LINK_MODULES})
  if(NOT DEFINED MP5_MOD_${M}_SRCS)
    message(STATUS "module ${M}: not in configure.py, skipped")
    continue()
  endif()
  set(tgt mp5mod_${M})
  add_library(${tgt} OBJECT ${MP5_MOD_${M}_SRCS})
  mp5_game_target(${tgt})
  # no STB_GNU_UNIQUE template/inline statics: objcopy --keep-global-symbol cannot localise them, so two modules would collide (or share one copy)
  target_compile_options(${tgt} PRIVATE -fno-gnu-unique)
  # K&R / implicit declaration fixes (tools/port/kr_audit.py): this module's real prototypes, TARGET_PC builds only
  list(GET MP5_MOD_${M}_SRCS 0 _first_src)
  if(_first_src MATCHES "/src/REL/([^/]+)/")
    string(TOLOWER "${CMAKE_MATCH_1}" _krm)
    if(EXISTS ${PORTD}/include/port/kr/${_krm}.h)
      target_compile_options(${tgt} PRIVATE "SHELL:-include ${PORTD}/include/port/kr/${_krm}.h")
    endif()
  endif()
  set(pre ${CMAKE_BINARY_DIR}/modules/${M}.pre.o)
  set(fin ${CMAKE_BINARY_DIR}/modules/${M}.o)
  set(P pm_${M}_)
  add_custom_command(OUTPUT ${fin}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/modules
    COMMAND ${MP5_LD} -m elf_i386 -r -d --force-group-allocation -T ${MP5_MODFOLD_LD} -o ${pre} $<TARGET_OBJECTS:${tgt}>
    COMMAND ${MP5_OBJCOPY}
      --redefine-sym ObjectSetup=${P}ObjectSetup --redefine-sym _prolog=${P}prolog --redefine-sym _epilog=${P}epilog
      --keep-global-symbol=${P}ObjectSetup --keep-global-symbol=${P}prolog --keep-global-symbol=${P}epilog
      --rename-section .data=pm_${M}_data --rename-section .bss=pm_${M}_bss
      --rename-section .init_array=pm_${M}_ctors
      ${pre} ${fin}
    COMMAND ${Python3_EXECUTABLE} ${PORTD}/tools/check_module_sections.py ${M} ${fin}
    DEPENDS ${tgt} $<TARGET_OBJECTS:${tgt}> ${MP5_MODFOLD_LD} ${PORTD}/tools/check_module_sections.py
    COMMAND_EXPAND_LISTS VERBATIM)
  list(APPEND MP5_MODULE_OBJS ${fin})
  list(APPEND MP5_MODULE_PAIRS "${MP5_MOD_${M}_NAME}=${P}=${fin}")
endforeach()

set(MP5_STUB_ARGS "")
foreach(S ${MP5_STUB_NAMES})
  list(APPEND MP5_STUB_ARGS --stub ${S})
endforeach()
list(LENGTH MP5_MODULE_OBJS _nlinked)
list(LENGTH MP5_STUB_NAMES _nstub)
message(STATUS "modules: ${_nlinked} linked, ${_nstub} stubbed (not ported yet)")
set(MP5_MODULE_TABLE_C ${CMAKE_BINARY_DIR}/port_modules.c)
add_custom_command(OUTPUT ${MP5_MODULE_TABLE_C}
  COMMAND ${Python3_EXECUTABLE} ${PORTD}/tools/gen_module_table.py ${MP5_MODULE_TABLE_C} ${MP5_STUB_ARGS} ${MP5_MODULE_PAIRS}
  DEPENDS ${MP5_MODULE_OBJS} ${PORTD}/tools/gen_module_table.py VERBATIM)
set_source_files_properties(${MP5_MODULE_OBJS} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
