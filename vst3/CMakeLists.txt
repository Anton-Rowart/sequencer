cmake_minimum_required(VERSION 3.22)
project(LavSequencer VERSION 0.2.2)
set(CMAKE_CXX_STANDARD 17)
if(NOT DEFINED JUCE_DIR)
  message(FATAL_ERROR "Set JUCE_DIR to a JUCE 8.0.9 checkout")
endif()
add_subdirectory("${JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")
juce_add_plugin(LavSequencer
  COMPANY_NAME "Rowart"
  PLUGIN_MANUFACTURER_CODE RoAr
  PLUGIN_CODE Lseq
  FORMATS VST3
  PRODUCT_NAME "LAV Sequencer"
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT TRUE
  IS_MIDI_EFFECT FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE
  NEEDS_WEB_BROWSER TRUE
  NEEDS_WEBVIEW2 TRUE
  VST3_CATEGORIES Instrument)
juce_add_binary_data(LavUI SOURCES ui/index.html ui/renderer.js ui/bridge.js ui/apc.jpg)
target_sources(LavSequencer PRIVATE Plugin.cpp)
target_link_libraries(LavSequencer PRIVATE LavUI)
if(WIN32)
  target_link_libraries(LavSequencer PRIVATE winmm)
endif()
target_compile_definitions(LavSequencer PRIVATE JUCE_WEB_BROWSER=1 JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(LavSequencer PRIVATE juce::juce_audio_utils juce::juce_gui_extra juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

juce_add_console_app(LavPatternTest PRODUCT_NAME "LAV pattern test")
target_sources(LavPatternTest PRIVATE PatternTest.cpp)
target_link_libraries(LavPatternTest PRIVATE juce::juce_core)

add_executable(LavModelTest model-check.cpp)

juce_add_console_app(LavHostTest PRODUCT_NAME "LAV host test")
target_sources(LavHostTest PRIVATE HostTest.cpp)
target_compile_definitions(LavHostTest PRIVATE JUCE_MODAL_LOOPS_PERMITTED=1 JUCE_WEB_BROWSER=1 JUCE_USE_CURL=0 JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1)
target_link_libraries(LavHostTest PRIVATE LavSequencer juce::juce_audio_utils)
