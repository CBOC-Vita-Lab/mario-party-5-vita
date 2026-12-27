# MP5 native port: audio (P3-B).  include() this from port/CMakeLists.txt after the game flags (MP5_INCS, MP5_DEFS,
# MP5_C_FLAGS) are set. Defines:
#   mp5_musyx_pc  AxioDL musyx (third_party/musyx), PC software renderer, no SDL, built -m32 with the host flags
#   mp5_audio     msm (src/msm/*.c, with BYTESWAPPING table swapping) + port/audio glue (mixer, sinks, AI layer, msm_swap.c)
#                 + mp5_musyx_pc. Link it into the executable; it replaces mp5_musyx and runtime/audio_stub.c.
# Variable MP5_AUDIO_INCLUDE_DIRS: directories that must come BEFORE the decomp's include/ for every game source that includes
#   musyx/*.h or msm headers (AxioDL's musyx headers are the ones that match the library). Prepend it to MP5_INCS.
# Target mp5_audio_test (option MP5_AUDIO_TEST, default ON when mp5_runtime exists): see port/audio/test/audio_test.c
if(NOT DEFINED PORTD)
  set(PORTD ${CMAKE_CURRENT_LIST_DIR}/..)
  get_filename_component(PORTD "${PORTD}" ABSOLUTE)
endif()
if(NOT DEFINED MP5_ROOT)
  get_filename_component(MP5_ROOT "${PORTD}/.." ABSOLUTE)
endif()

set(MUSYX_DIR ${PORTD}/third_party/musyx)
set(MP5_AUDIO_INCLUDE_DIRS ${MUSYX_DIR}/include ${PORTD}/audio)

# ---- AxioDL musyx (same file list as its CMakeLists.txt; hw_pc_null.c = no device, the mixer pulls with sndPCRender) ----------
set(_mx ${MUSYX_DIR}/src/musyx/runtime)
add_library(mp5_musyx_pc STATIC
  ${_mx}/seq.c ${_mx}/synth.c ${_mx}/seq_api.c ${_mx}/snd_synthapi.c ${_mx}/stream.c ${_mx}/synthdata.c ${_mx}/synthmacros.c
  ${_mx}/synthvoice.c ${_mx}/synth_ac.c ${_mx}/synth_adsr.c ${_mx}/synth_vsamples.c ${_mx}/synth_dbtab.c ${_mx}/s_data.c
  ${_mx}/hw_dspctrl.c ${_mx}/hw_volconv.c ${_mx}/snd3d.c ${_mx}/snd_init.c ${_mx}/snd_math.c ${_mx}/snd_midictrl.c
  ${_mx}/snd_service.c ${_mx}/hardware.c ${_mx}/hw_aramdma.c ${_mx}/hw_dolphin.c ${_mx}/hw_pc_output.c ${_mx}/hw_pc_rate.c
  ${_mx}/hw_pc_vsample.c ${_mx}/hw_pc_song.c ${_mx}/hw_pc_samples.c ${_mx}/hw_pc_assets.c ${_mx}/hw_pc_decode.c ${_mx}/hw_pc.c
  ${_mx}/hw_memory.c ${_mx}/hw_lib_dolphin.c ${_mx}/hw_pc_null.c
  ${_mx}/CheapReverb/creverb_fx.c ${_mx}/CheapReverb/creverb.c ${_mx}/StdReverb/reverb_fx.c ${_mx}/StdReverb/reverb.c
  ${_mx}/Delay/delay_fx.c ${_mx}/Chorus/chorus_fx.c)
target_include_directories(mp5_musyx_pc PUBLIC ${MUSYX_DIR}/include)
target_compile_definitions(mp5_musyx_pc PUBLIC MUSY_TARGET=MUSY_TARGET_PC
  MUSY_VERSION_MAJOR=1 MUSY_VERSION_MINOR=5 MUSY_VERSION_PATCH=4)
target_compile_definitions(mp5_musyx_pc PRIVATE $<$<CONFIG:Release,RelWithDebInfo,MinSizeRel>:NDEBUG>)
if(MP5_VITA)
  target_compile_options(mp5_musyx_pc PRIVATE -std=gnu11 -w -O3 -fno-strict-aliasing)
else()
  target_compile_options(mp5_musyx_pc PRIVATE -std=gnu11 -w -O2 -fno-strict-aliasing)
endif()
set_target_properties(mp5_musyx_pc PROPERTIES C_STANDARD 11)
target_link_libraries(mp5_musyx_pc PUBLIC m)

# ---- msm + glue ----------------------------------------------------------------------------------------------------------
if(NOT DEFINED MP5_C_FLAGS)
  set(MP5_C_FLAGS -funsigned-char -fno-strict-aliasing -fwrapv -ffp-contract=off -fpermissive -w -g
      -include ${PORTD}/include/port/pc_compat.h -idirafter ${MP5_ROOT}/include)
endif()
if(NOT DEFINED MP5_DEFS)
  set(MP5_DEFS TARGET_PC=1 BYTESWAPPING=1 TARGET_HOST=1 VERSION=0 MTX_USE_C=1)
endif()
if(NOT DEFINED MP5_INCS)
  set(MP5_INCS ${PORTD}/include ${PORTD}/third_party ${MP5_ROOT}/src)
endif()
add_library(mp5_audio STATIC
  ${MP5_ROOT}/src/msm/msmfio.c ${MP5_ROOT}/src/msm/msmmem.c ${MP5_ROOT}/src/msm/msmmus.c ${MP5_ROOT}/src/msm/msmse.c
  ${MP5_ROOT}/src/msm/msmstream.c ${MP5_ROOT}/src/msm/msmsys.c
  ${PORTD}/audio/msm_swap.c ${PORTD}/audio/port_audio.c ${PORTD}/audio/ai_host.c ${PORTD}/audio/audio_sync.c)
# every msm call from the game takes the audio lock (audio_sync.c): the mixer may be running beside it
set(_msm_api
  msmSeSetParam msmSePlay msmSeStop msmSePauseAll msmSePause msmSeStopAll msmSeSetListener msmSeUpdataListener msmSeDelListener msmSeGetStatus
  msmSeGetNumPlay msmSeGetEntryID msmSeSetMasterVolume msmMusPlay msmMusStop msmMusPauseAll msmMusPause msmMusGetMidiCtrl msmMusStopAll
  msmMusGetStatus msmMusGetNumPlay msmMusSetMasterVolume msmMusFdoutEnd msmStreamPlay msmStreamStop msmStreamPauseAll msmStreamPause
  msmStreamStopAll msmStreamGetStatus msmStreamSetParam msmStreamSetMasterVolume msmSysSetAux msmSysSetOutputMode msmSysDelGroupAll
  msmSysDelGroupBase msmSysInit msmSysPeriodicPhaseReset)
foreach(_f ${_msm_api})
  target_link_options(mp5_audio INTERFACE -Wl,--wrap=${_f})
endforeach()
target_include_directories(mp5_audio PUBLIC ${MP5_AUDIO_INCLUDE_DIRS} PRIVATE ${MP5_INCS})
if(MP5_VITA)
  target_include_directories(mp5_audio PRIVATE ${PORTD}/vita/src)
endif()
target_compile_definitions(mp5_audio PRIVATE ${MP5_DEFS})
target_compile_options(mp5_audio PRIVATE ${MP5_C_FLAGS})
target_link_libraries(mp5_audio PUBLIC mp5_musyx_pc)

# ---- host test: msm + musyx + the real runtime DVD/ARAM/OS pieces (no GX), writes a WAV --------------------------------------
option(MP5_AUDIO_TEST "build mp5_audio_test (host test program for the native audio)" ON)
if(MP5_AUDIO_TEST)
  set(_rt ${PORTD}/runtime)
  add_executable(mp5_audio_test ${PORTD}/audio/test/audio_test.c ${PORTD}/audio/test/test_stubs.c
    ${_rt}/dvd_host.c ${_rt}/ar_host.c ${_rt}/os_host.c ${_rt}/os_heap.c ${_rt}/host_util.c)
  target_include_directories(mp5_audio_test PRIVATE ${MP5_AUDIO_INCLUDE_DIRS} ${MP5_INCS} ${_rt})
  target_compile_definitions(mp5_audio_test PRIVATE ${MP5_DEFS} MP5_NO_HITCH)
  target_compile_options(mp5_audio_test PRIVATE ${MP5_C_FLAGS})
  target_link_libraries(mp5_audio_test PRIVATE mp5_audio m pthread)
endif()
