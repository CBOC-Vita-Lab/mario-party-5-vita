# Mario Party 5 native port: host test build.  Target mp5_host32 = x86 32-bit (-m32), headless, null GX back end.
#   cmake -S port -B build/host32 -G Ninja && ninja -C build/host32 mp5_host32
#   MP5_DISC=/path/to/mp5-disc build/host32/mp5_host32 --frames 600
cmake_minimum_required(VERSION 3.20)
# Shared compiler cache: every build dir (host32, p5b, e3gl, vita, ...) reuses the same compiles.
# Cache in $HOME/.ccache (MP5_NO_CCACHE=ON to turn off).
option(MP5_NO_CCACHE "do not use ccache" OFF)
find_program(MP5_CCACHE ccache)
if(MP5_CCACHE AND NOT MP5_NO_CCACHE)
  set(CMAKE_C_COMPILER_LAUNCHER ${MP5_CCACHE} CACHE STRING "" FORCE)
  set(CMAKE_CXX_COMPILER_LAUNCHER ${MP5_CCACHE} CACHE STRING "" FORCE)
endif()
project(mp5_port C CXX ASM)

set(MP5_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
get_filename_component(MP5_ROOT "${MP5_ROOT}" ABSOLUTE)
set(PORTD ${CMAKE_CURRENT_SOURCE_DIR})

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

# ---- options --------------------------------------------------------------------------------------------------------
set(MP5_HOST_FLAGS -m32 -fno-pie)                      # host test build is always x86 32-bit (32-bit pointers, little endian, as the Vita)
add_compile_options(${MP5_HOST_FLAGS})
add_compile_options(-ftrivial-auto-var-init=zero)      # as cmake/vita.cmake: a variable that is never set has the same value here as on the Vita
add_link_options(${MP5_HOST_FLAGS})

# Modules (RELs) linked statically: the list port/generated/modules_ok.txt written by tools/sync_modules.sh (modules whose sources are
# complete). Every other overlay gets a generated stub. -DMP5_LINK_MODULES="a;b" overrides (then no file is used).
set(MP5_MODULES_FILE "")
set(MP5_LINK_MODULES "" CACHE STRING "REL modules linked into the executable (src/REL/<name>); empty = port/generated/modules_ok.txt")
if(NOT MP5_LINK_MODULES)
  if(EXISTS ${PORTD}/generated/modules_ok.txt)
    set(MP5_MODULES_FILE ${PORTD}/generated/modules_ok.txt)
  else()
    set(MP5_LINK_MODULES bootDll fileseldll mdselDll mdpartyDll instDll selmenuDll sequencedll e3bootdll actmanDLL)
  endif()
endif()
# (no dtk-generated *.inc asset directory any more: the Nintendo data blobs are read from the player's disc at run time, port/runtime/nindata.c)
set(MP5_GX_BACKEND "null" CACHE STRING "vgx back end: null | gl")

# ---- flags common to everything compiled from game sources ------------------------------------------------------------
# -idirafter include: the decomp's include/ shadows libc (math.h, stdint.h ...); on the host the system headers win and
# port/include/port/pc_compat.h (force-included) neutralises the shadow copies that are reached by relative includes.
set(MP5_DEFS MUSY_TARGET=MUSY_TARGET_PC TARGET_PC=1 BYTESWAPPING=1 TARGET_HOST=1 VERSION=0
    MUSY_VERSION_MAJOR=1 MUSY_VERSION_MINOR=5 MUSY_VERSION_PATCH=4)

# case-insensitive module directory names (the decomp writes REL/m507Dll/ and REL/m507dll/ for the same dir)
set(CASEFIX ${CMAKE_BINARY_DIR}/casefix)
file(MAKE_DIRECTORY ${CASEFIX}/REL)
file(GLOB _reldirs LIST_DIRECTORIES true RELATIVE ${MP5_ROOT}/src/REL ${MP5_ROOT}/src/REL/*)
foreach(d ${_reldirs})
  if(IS_DIRECTORY ${MP5_ROOT}/src/REL/${d})
    set(_names ${d})
    string(TOLOWER ${d} _l)
    list(APPEND _names ${_l})
    string(REGEX REPLACE "[dD][lL][lL]$" "Dll" _a ${d})
    string(REGEX REPLACE "[dD][lL][lL]$" "dll" _b ${d})
    string(REGEX REPLACE "[dD][lL][lL]$" "DLL" _c ${d})
    list(APPEND _names ${_a} ${_b} ${_c})
    list(REMOVE_DUPLICATES _names)
    foreach(n ${_names})
      if(NOT EXISTS ${CASEFIX}/REL/${n})
        file(CREATE_LINK ${MP5_ROOT}/src/REL/${d} ${CASEFIX}/REL/${n} SYMBOLIC)
      endif()
    endforeach()
  endif()
endforeach()

set(MP5_INCS ${PORTD}/include ${PORTD}/config ${PORTD}/vita/src/ui ${PORTD}/net/ui ${PORTD}/third_party ${MP5_ROOT}/src ${CASEFIX})
# -fno-aggressive-loop-optimizations: the game's loops read past the end of small arrays (MWCC allowed it); without the flag GCC takes such a read as proof that
# the loop ends earlier and drops branches (ToueiDispInit's i != 7 case: black orbs on the file select screen)
set(MP5_C_FLAGS -funsigned-char -fno-strict-aliasing -fwrapv -fno-aggressive-loop-optimizations -ffp-contract=off -fpermissive -w -g
    -include ${PORTD}/include/port/pc_compat.h -idirafter ${MP5_ROOT}/include)
# C++ minigames were written for MWCC, which does not enforce access control (private/protected members used across classes)
list(APPEND MP5_C_FLAGS $<$<COMPILE_LANGUAGE:CXX>:-fno-access-control>)
# the game's TARGET_PC header declares the aurora 4-argument GXSetArray; the retail SDK's is 3 arguments: wrap it
list(APPEND MP5_DEFS GXSetArray=port_GXSetArray MTX_USE_C=1)

# -DMP5_SANITIZE=ON (host): AddressSanitizer + UBSan's bounds and null checks over everything compiled from game sources and the port runtime (not over
# the renderer).  The game's own heap gets red zones and poisoned free blocks (src/game/memory.c); one run reports every finding once and goes on:
#   ASAN_OPTIONS=halt_on_error=0:detect_leaks=0:detect_odr_violation=0:quarantine_size_mb=24:symbolize=0  UBSAN_OPTIONS=print_stacktrace=1:symbolize=0
# port/tools/san_report.py turns the logs into one list.
option(MP5_SANITIZE "host build with AddressSanitizer and UBSan bounds/null" OFF)
set(MP5_SAN_FLAGS "")
if(MP5_SANITIZE)
  set(MP5_SAN_FLAGS -O1 -g1 -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-common -fno-stack-protector
      -fsanitize=address,bounds,null -fsanitize-recover=address,bounds,null "SHELL:--param asan-instrumentation-with-call-threshold=1000000" -DMP5_SANITIZE=1)
  add_link_options(-fsanitize=address,undefined)
endif()

# native audio (P3-B): msm + AxioDL musyx + mixer (target mp5_audio); its musyx headers must win over include/musyx
include(${PORTD}/cmake/audio.cmake)
set(MP5_INCS ${MP5_AUDIO_INCLUDE_DIRS} ${MP5_INCS})

# THP movie decoder (P5-C): target mp5_thp
include(${PORTD}/cmake/thp.cmake)
if(MP5_SANITIZE)
  target_compile_options(mp5_audio PRIVATE ${MP5_SAN_FLAGS})
  target_compile_options(mp5_musyx_pc PRIVATE ${MP5_SAN_FLAGS})
  target_compile_options(mp5_thp PRIVATE ${MP5_SAN_FLAGS})
endif()

function(mp5_game_target tgt)
  target_include_directories(${tgt} PRIVATE ${MP5_INCS})
  target_compile_definitions(${tgt} PRIVATE ${MP5_DEFS})
  target_compile_options(${tgt} PRIVATE ${MP5_C_FLAGS} ${MP5_SAN_FLAGS})
endfunction()

# ---- 1. DOL engine -----------------------------------------------------------------------------------------------------
file(GLOB MP5_GAME_SRCS CONFIGURE_DEPENDS ${MP5_ROOT}/src/game/*.c ${MP5_ROOT}/src/libhu/*.c
     ${MP5_ROOT}/src/zlib/*.c)
file(GLOB_RECURSE MP5_GAME_SUB_SRCS CONFIGURE_DEPENDS ${MP5_ROOT}/src/game/board/*.c ${MP5_ROOT}/src/game/mg/*.c)
list(APPEND MP5_GAME_SRCS ${MP5_GAME_SUB_SRCS} ${MP5_ROOT}/src/REL/nintendo/data.c)   # nintendoData (boot logo), part of the DOL
# jmp.c is the PPC setjmp/longjmp used by the original process switching: replaced by libco under TARGET_PC
list(FILTER MP5_GAME_SRCS EXCLUDE REGEX "/src/game/jmp\\.c$")
add_library(mp5_game STATIC ${MP5_GAME_SRCS})
mp5_game_target(mp5_game)
# K&R / implicit declaration fixes for the DOL (tools/port/kr_audit.py): real prototypes, TARGET_PC builds only
file(GLOB _kr_dol CONFIGURE_DEPENDS ${PORTD}/include/port/kr/dol.h)
if(_kr_dol)
  target_compile_options(mp5_game PRIVATE "SHELL:-include ${PORTD}/include/port/kr/dol.h")   # SHELL: keeps cmake from merging it with the other -include
endif()
include(${PORTD}/config/config.cmake)   # V2b: prompts / settings page / control layouts
target_sources(mp5_game PRIVATE ${PORTD}/net/ui/hub_page.c)   # M1-3: Multiplayer hub page (mode select hint)
set_source_files_properties(${PORTD}/net/ui/hub_page.c PROPERTIES COMPILE_OPTIONS "-I${PORTD}/net/vendor")   # its include of mp5net_hub.h -> hdnet.h
target_sources(mp5_game PRIVATE ${PORTD}/net/ui/report_page.c)   # P6: "Send a problem report" page (About tab of Settings); the queue is vita/src/vita_report.c
target_sources(mp5_game PRIVATE ${PORTD}/net/ui/lobby_page.c)   # M2-2: lobby page (a static library: only linked into the exe when the game hook calls mp5_lobby_run)
set_source_files_properties(${PORTD}/net/ui/lobby_page.c PROPERTIES COMPILE_OPTIONS "-I${PORTD}/net/vendor")   # its include of mp5net_hub.h -> hdnet.h
target_sources(mp5_game PRIVATE ${PORTD}/net/ui/online_page.c)   # M3-4: the Online pages (live with MP5HUB_ONLINE: Vita MP5_VITA_ONLINE in cmake/vita.cmake, host MP5_HOST_ONLINE below; else one "not available" screen)
set_source_files_properties(${PORTD}/net/ui/online_page.c PROPERTIES COMPILE_OPTIONS "-I${PORTD}/net/vendor")
# hub_page.c reaches mp5_online_page_run through a weak reference, which does not pull a member out of the static library: force it in
target_link_options(mp5_game INTERFACE "-Wl,-u,mp5_online_page_run")
target_sources(mp5_game PRIVATE ${PORTD}/net/ui/stall_overlay.c)   # M2-3: stall banner + Leave (pixels only; engine glue behind MP5_STALL_NET)
target_sources(mp5_game PRIVATE ${PORTD}/net/ui/ping_hud.c)   # P12b: Settings > Vita > Ping Display (drawn by window.c's overlay)
set_source_files_properties(${PORTD}/net/ui/ping_hud.c PROPERTIES COMPILE_DEFINITIONS MP5_PING_NET COMPILE_OPTIONS "-I${PORTD}/net;-I${PORTD}/net/vendor")
target_sources(mp5_game PRIVATE ${PORTD}/net/mp5net_det.c)   # M0-2: session clock + seeds (mp5net_det_enter/leave, host test entry MP5_NET_DET)
target_sources(mp5_game PRIVATE ${PORTD}/net/mp5net_digest.c)   # M0-1: state digest + logs (MP5_NET_DIGEST_LOG, MP5_NET_STATE_LOG, MP5_TEST_DESYNC_AT)
# M0-7: game hooks for multiplayer (PADRead sync, begin / end at omDLLStart, CPU takeover, session card, stall banner glue, host test entry MP5_NET_ROLE)
target_sources(mp5_game PRIVATE ${PORTD}/net/mp5net_game.c)
set_source_files_properties(${PORTD}/net/mp5net_game.c PROPERTIES INCLUDE_DIRECTORIES "${PORTD}/net;${PORTD}/net/vendor")
# the lockstep engine + LAN hub with the plain UDP link (C++17, own flags: the game's forced includes must not reach it); VLink / online transports: Vita build
add_library(mp5_net STATIC ${PORTD}/net/mp5net_core.cpp ${PORTD}/net/mp5net_hub.cpp ${PORTD}/net/vendor/hdnet_tx_udp.cpp ${PORTD}/net/vendor/hdnet_auth.cpp
            ${PORTD}/net/vendor/vlink/online/np_crypto.cpp ${PORTD}/net/vendor/vlink/online/third_party/monocypher/monocypher.c)
target_sources(mp5_game PRIVATE ${PORTD}/net/mp5net_save.c)   # M2-4: end-of-party save merge
set_target_properties(mp5_net PROPERTIES CXX_STANDARD 17)
target_include_directories(mp5_net PRIVATE ${PORTD}/net ${PORTD}/net/vendor ${PORTD}/net/vendor/vlink ${PORTD}/net/vendor/vlink/online)
if(MP5_VITA)
  set(_mp5_opt -O3)
else()
  set(_mp5_opt -O2)
endif()
target_compile_options(mp5_net PRIVATE ${_mp5_opt} -w)
target_link_libraries(mp5_game PUBLIC mp5_net)
# M3-4: online play on the host build (the service client, the hub's online part, the vendored VLink / online transport: STUN, punch, TURN; the desktop UDP backend and the
# plain-HTTP client for the local fake of the service, the test keyboard).  The Vita build gets the same code from cmake/vita.cmake (mp5_vita_net_wire).
option(MP5_HOST_ONLINE "host build: compile the online play code (mp5svc, MP5HUB_ONLINE) and turn the Online pages on" ON)
if(MP5_HOST_ONLINE AND NOT MP5_VITA)
  set(_nv ${PORTD}/net/vendor)
  set(_nvl ${_nv}/vlink)
  set(_nvo ${_nvl}/online)
  target_sources(mp5_net PRIVATE ${PORTD}/net/mp5svc.cpp ${_nv}/hdnet_tx_vlink.cpp ${_nv}/hdnet_port_log.cpp
    ${_nvl}/vlink.cpp ${_nvl}/vlink_udp.cpp ${_nvl}/vlink_online.cpp ${_nvl}/np_glue.cpp ${_nvl}/np_https.cpp ${_nvl}/np_https_sys.cpp ${_nvl}/np_keyboard_host.cpp
    ${_nvo}/np_net.cpp ${_nvo}/np_hash.cpp ${_nvo}/np_turn.cpp ${_nvo}/np_stun.cpp ${_nvo}/np_peer.cpp ${_nvo}/np_online.cpp ${_nvo}/np_fault.cpp ${_nvo}/np_signal_fake.cpp
    ${_nvo}/np_signal_http.cpp ${_nvo}/np_http.cpp ${_nvo}/np_http_plain.cpp ${_nvo}/np_udp_posix.cpp ${_nvo}/np_upnp.cpp ${_nvo}/np_natpmp.cpp)
  target_compile_definitions(mp5_net PRIVATE MP5HUB_VLINK=1 MP5HUB_ONLINE=1)
  target_link_libraries(mp5_net PUBLIC pthread)
  set_source_files_properties(${PORTD}/net/ui/online_page.c PROPERTIES COMPILE_DEFINITIONS MP5HUB_ONLINE=1)
  target_sources(mp5_game PRIVATE ${PORTD}/net/mp5net_settings.c)   # Online Settings -> service client, as on the Vita (else that page has no account here and goes untested)
  set_source_files_properties(${PORTD}/net/mp5net_settings.c PROPERTIES COMPILE_DEFINITIONS MP5_NETSET_SVC=1)
  target_link_options(mp5_game INTERFACE "LINKER:-u,mp5net_settings_apply")   # the pages name it through weak references, which do not pull a member out of a library
endif()


# libco (ISC): stack switching for HuPrc processes
add_library(mp5_libco STATIC ${PORTD}/third_party/libco/libco.c)
target_compile_options(mp5_libco PRIVATE -w ${_mp5_opt} ${MP5_SAN_FLAGS})

# ---- 2. GX: retail SDK + vgx --------------------------------------------------------------------------------------------
add_subdirectory(${PORTD}/gx gx)

# ---- 3. portable Dolphin SDK pieces (Melee HD's decompiled SDK) ---------------------------------------------------------
set(MTXD ${PORTD}/sdk/dolphin/src/dolphin/mtx)
set(MTX_GEN "")
foreach(f mtx mtx44 mtxstack mtxvec vec)
  add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/mtx_gen/${f}.c
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/mtx_gen
    COMMAND python3 ${PORTD}/tools/strip_asm.py ${MTXD}/${f}.c ${CMAKE_BINARY_DIR}/mtx_gen/${f}.c
    DEPENDS ${MTXD}/${f}.c ${PORTD}/tools/strip_asm.py)
  list(APPEND MTX_GEN ${CMAKE_BINARY_DIR}/mtx_gen/${f}.c)
endforeach()
add_library(mp5_sdk STATIC ${MTX_GEN})
target_include_directories(mp5_sdk SYSTEM PRIVATE ${PORTD}/gx/vgx/include)
target_include_directories(mp5_sdk PRIVATE ${PORTD}/gx/sdk-gx/include ${PORTD}/sdk/dolphin/include ${MTXD})
target_compile_options(mp5_sdk PRIVATE -w ${_mp5_opt} -fno-strict-aliasing -fms-extensions "SHELL:-include ${PORTD}/gx/sdk-gx/port/gx_prelude.h")
if(MP5_VITA)
  target_compile_definitions(mp5_sdk PRIVATE NDEBUG)
endif()

# ---- 4. port runtime ---------------------------------------------------------------------------------------------------
file(GLOB MP5_RT_C CONFIGURE_DEPENDS ${PORTD}/runtime/*.c ${PORTD}/runtime/*.cpp ${PORTD}/config/*.c)
add_library(mp5_runtime STATIC ${MP5_RT_C})
mp5_game_target(mp5_runtime)
target_include_directories(mp5_runtime PRIVATE ${PORTD}/runtime ${PORTD}/gx/sdk-gx/include)
option(MP5_HOST_SETTINGS_PAGE "host exe: link the real in-game Settings page (port/vita/src/ui/settings_page.c) instead of the no-op stubs in runtime/misc_stub.c" OFF)
if(MP5_HOST_SETTINGS_PAGE)
  set_source_files_properties(${PORTD}/runtime/misc_stub.c PROPERTIES COMPILE_DEFINITIONS MP5_HOST_REAL_SETTINGS=1)
endif()
# Host test build only: the game modules use x87 maths on 32-bit x86, the console does not.  Super Duel's trial stage puts every vertex into a
# grid cell by truncating; with x87 excess precision a whole row of cells stays empty and the smoothing pass reads a NULL (never on the console).
if(NOT VITA AND NOT CMAKE_CROSSCOMPILING)
  set_source_files_properties(${MP5_ROOT}/src/REL/sd00dll/stage.c PROPERTIES COMPILE_OPTIONS "-msse2;-mfpmath=sse")
endif()
set_source_files_properties(${PORTD}/runtime/minicoro.c PROPERTIES COMPILE_OPTIONS "${_mp5_opt}")

# ---- 5. modules --------------------------------------------------------------------------------------------------------
include(${PORTD}/cmake/modules.cmake)

# (port/cmake/vita.cmake is the Vita driver's (port/vita/build-vita.sh), not included here.)

# ---- 6. executable -----------------------------------------------------------------------------------------------------
add_executable(mp5_host32 ${PORTD}/host/host_main.c ${PORTD}/host/gfx/shots.c ${MP5_MODULE_TABLE_C} ${MP5_MODULE_OBJS})
mp5_game_target(mp5_host32)
target_include_directories(mp5_host32 PRIVATE ${PORTD}/runtime)
if(MP5_SANITIZE)
  add_library(mp5_sanhook OBJECT ${PORTD}/host/san_hook.c)
  target_compile_options(mp5_sanhook PRIVATE -O1 -g1 -fno-omit-frame-pointer)
  target_sources(mp5_host32 PRIVATE $<TARGET_OBJECTS:mp5_sanhook>)
endif()
option(MP5_ALLOW_UNDEFINED "link even with unresolved symbols (calls into them crash with a backtrace)" OFF)
if(MP5_ALLOW_UNDEFINED)
  target_link_options(mp5_host32 PRIVATE -Wl,--unresolved-symbols=ignore-all)
endif()
# the runtime's OSPanic (abort with message) must win over src/game/fault.c's console-style OSPanic: runtime comes first in the group
target_link_options(mp5_host32 PRIVATE -Wl,--allow-multiple-definition -no-pie -Wl,-Map=${CMAKE_BINARY_DIR}/mp5_host32.map)
# the functions timed for the "[hitch]" lines (runtime/hitch.c)
target_link_options(mp5_host32 PRIVATE -Wl,--wrap=HuDecodeData -Wl,--wrap=Hu3DModelCreate -Wl,--wrap=HuSprAnimRead -Wl,--wrap=msmSysLoadGroup)
if(MP5_HOST_ONLINE)
  target_link_options(mp5_host32 PRIVATE -Wl,-u,NpKeyboardOpen)
endif()
target_link_libraries(mp5_host32 PRIVATE
  -Wl,--start-group mp5_runtime mp5_game mp5_audio mp5_thp mp5_sdk mp5_libco mp5_gxglue mp5_gxvert mp5_gxsdk mp5_vgxcore -Wl,--end-group
  m pthread dl stdc++)
if(MP5_GX_BACKEND STREQUAL "gl")
  target_link_libraries(mp5_host32 PRIVATE EGL GLESv2)
endif()
