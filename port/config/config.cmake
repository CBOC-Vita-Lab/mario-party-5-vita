# V2b: controls, prompts and settings.  One line in port/CMakeLists.txt, after the mp5_game and mp5_runtime targets exist (host and Vita builds):
#     include(${PORTD}/config/config.cmake)
# Game side (window.c / gamemes.c / mdoption.c call these): compiled into mp5_game.
set(MP5_UI_DIR ${PORTD}/vita/src/ui)
# (config/*.c = mp5_settings.c, mp5_msgfix.c are already in mp5_runtime through its glob in CMakeLists.txt)
target_sources(mp5_game PRIVATE
  ${MP5_UI_DIR}/controls_layout.c
  ${MP5_UI_DIR}/prompts.c
  ${MP5_UI_DIR}/padworld.c
  ${MP5_UI_DIR}/gcart.c
  ${MP5_UI_DIR}/settings_page.c)
target_include_directories(mp5_game PRIVATE ${PORTD}/config ${MP5_UI_DIR})
# Vita platform side (pad_map.c, pad_map_core.c) is listed by cmake/vita.cmake: sources port/vita/src/pad_map.c port/vita/src/pad_map_core.c,
# include dirs port/config and port/vita/src/ui.  The host build has no use for them (scripted pads).
