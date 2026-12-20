cmake_minimum_required(VERSION 3.22)
project(LavSequencer VERSION 0.1.0)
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
  VST3_CATEGORIES Instrument)
target_sources(LavSequencer PRIVATE Plugin.cpp)
target_compile_definitions(LavSequencer PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(LavSequencer PRIVATE juce::juce_audio_utils juce::juce_gui_extra juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
juce_add_console_app(LavSmoke PRODUCT_NAME "LAV smoke test")
target_sources(LavSmoke PRIVATE Test.cpp)
target_compile_definitions(LavSmoke PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(LavSmoke PRIVATE LavSequencer juce::juce_audio_utils)
