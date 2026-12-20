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
  NEEDS_WEB_BROWSER TRUE
  NEEDS_WEBVIEW2 TRUE
  VST3_CATEGORIES Instrument)
juce_add_binary_data(LavUI SOURCES ui/index.html ui/renderer.js ui/bridge.js)
target_sources(LavSequencer PRIVATE Plugin.cpp)
target_link_libraries(LavSequencer PRIVATE LavUI)
if(NOT DEFINED LINK_DIR)
  get_filename_component(LINK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../vendor/link" ABSOLUTE)
endif()
target_include_directories(LavSequencer PRIVATE "${LINK_DIR}/include" "${LINK_DIR}/modules/asio-standalone/include")
target_compile_definitions(LavSequencer PRIVATE ASIO_STANDALONE=1 ASIO_NO_TYPEID=1 ASIO_VERSION_NAMESPACE=link_asio)
option(LAV_TEST_ISOLATED "Disable Link network discovery for isolated tests" OFF)
if(LAV_TEST_ISOLATED)
  target_compile_definitions(LavSequencer PRIVATE LAV_TEST_ISOLATED=1)
endif()
if(APPLE)
  target_compile_definitions(LavSequencer PRIVATE LINK_PLATFORM_UNIX=1 LINK_PLATFORM_MACOSX=1)
elseif(WIN32)
  target_compile_definitions(LavSequencer PRIVATE LINK_PLATFORM_WINDOWS=1 INCL_EXTRA_HTON_FUNCTIONS=1 _WIN32_WINNT=0x0601 NOMINMAX)
  target_link_libraries(LavSequencer PRIVATE ws2_32 iphlpapi)
endif()
target_compile_definitions(LavSequencer PRIVATE JUCE_WEB_BROWSER=1 JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(LavSequencer PRIVATE juce::juce_audio_utils juce::juce_gui_extra juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
if(LAV_TEST_ISOLATED)
  juce_add_console_app(LavSmoke PRODUCT_NAME "LAV smoke test")
  target_sources(LavSmoke PRIVATE Test.cpp)
  target_compile_definitions(LavSmoke PRIVATE JUCE_WEB_BROWSER=1 JUCE_USE_CURL=0 JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1 JUCE_MODAL_LOOPS_PERMITTED=1 JUCE_PLUGINHOST_VST3=1)
  target_link_libraries(LavSmoke PRIVATE LavSequencer juce::juce_audio_utils)
endif()

juce_add_console_app(LavPatternTest PRODUCT_NAME "LAV pattern test")
target_sources(LavPatternTest PRIVATE PatternTest.cpp)
target_link_libraries(LavPatternTest PRIVATE juce::juce_core)

add_executable(LavModelTest model-check.cpp)
