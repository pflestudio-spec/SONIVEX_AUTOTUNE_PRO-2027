cmake_minimum_required(VERSION 3.22)

project(MixAuraAutoTunePro VERSION 2.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Static MSVC runtime: no Visual C++ Redistributable needed on the user's machine
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(AT007_BUILD_TESTS "Build the offline DSP test executable" ON)
set(MIXAURA_PRODUCT "HEAVY" CACHE STRING "VST3 product to build: LIVE, HEAVY, or BOTH")
set_property(CACHE MIXAURA_PRODUCT PROPERTY STRINGS LIVE HEAVY BOTH)

# ---- JUCE: use a local copy with -DJUCE_DIR=path, otherwise download JUCE 8 ----
if(DEFINED JUCE_DIR)
    add_subdirectory(${JUCE_DIR} ${CMAKE_BINARY_DIR}/JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(JUCE)
endif()

# Two separately installable VST3 products. Both preserve the existing editor and parameter IDs.
function(add_mixaura_product target product_name bundle_id plugin_code low_latency_profile)
    juce_add_plugin(${target}
        COMPANY_NAME "Mix Aura"
        BUNDLE_ID "${bundle_id}"
        PLUGIN_MANUFACTURER_CODE MxAu
        PLUGIN_CODE ${plugin_code}
        FORMATS VST3
        PRODUCT_NAME "${product_name}"
        IS_SYNTH FALSE
        NEEDS_MIDI_INPUT TRUE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE
        VST3_CATEGORIES Fx Pitch\ Shift)

    target_sources(${target} PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/GUI/AuraLookAndFeel.cpp
        Source/GUI/VirtualKeyboard.cpp
        ${DSP_SOURCES})

    target_compile_definitions(${target} PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        MIXAURA_PRODUCT_LOW_LATENCY=${low_latency_profile})

    target_link_libraries(${target}
        PRIVATE juce::juce_audio_utils
        PUBLIC juce::juce_recommended_config_flags
               juce::juce_recommended_lto_flags
               juce::juce_recommended_warning_flags)
endfunction()

set(DSP_SOURCES
    Source/DSP/TuneEngine.cpp
    Source/PitchDetection/YinPitchDetector.cpp
    Source/PitchCorrection/PitchCorrector.cpp
    Source/PitchCorrection/PsolaShifter.cpp)

if(MIXAURA_PRODUCT STREQUAL "LIVE" OR MIXAURA_PRODUCT STREQUAL "BOTH")
    add_mixaura_product(MixAuraLive "MIXAURA AUTO TUNE LIVE"
        "com.mixaura.autotune.live" Lv01 1)
endif()
if(MIXAURA_PRODUCT STREQUAL "HEAVY" OR MIXAURA_PRODUCT STREQUAL "BOTH")
    add_mixaura_product(MixAuraHeavy "MIXAURA AUTO TUNE HEAVY"
        "com.mixaura.autotune.heavy" Hv01 0)
endif()
if(NOT MIXAURA_PRODUCT MATCHES "^(LIVE|HEAVY|BOTH)$")
    message(FATAL_ERROR "MIXAURA_PRODUCT must be LIVE, HEAVY, or BOTH")
endif()


if(AT007_BUILD_TESTS)
    add_executable(AutoTune007Tests tests/OfflineTest.cpp ${DSP_SOURCES})
    enable_testing()
    add_test(NAME AutoTune007DSP COMMAND AutoTune007Tests)
    add_executable(AutoTune007AudioTests tests/AudioQualityTest.cpp ${DSP_SOURCES})
    add_test(NAME AutoTune007Audio COMMAND AutoTune007AudioTests)
    add_executable(AutoTune007PsolaStressTests tests/PsolaStressTest.cpp Source/PitchCorrection/PsolaShifter.cpp)
    add_test(NAME AutoTune007PsolaStress COMMAND AutoTune007PsolaStressTests)
    add_executable(AutoTune007VocalRender tests/VocalRenderOffline.cpp ${DSP_SOURCES})
    # Offline renderer for owner-supplied PCM16 vocals. Arguments: input.wav output_prefix key scale.
    add_executable(AutoTune007RealVoiceTest tests/RealVoiceOfflineTest.cpp ${DSP_SOURCES})
    # Keep a real PCM vocal render in the standard CTest run. Previously this
    # executable was built but never registered, so CI could report green
    # without exercising the real-voice WAV validation path.
    add_test(NAME AutoTune007RealVoice
        COMMAND AutoTune007RealVoiceTest
            "${CMAKE_CURRENT_SOURCE_DIR}/test_audio/female_phrase_INPUT.wav"
            128 512)
endif()
