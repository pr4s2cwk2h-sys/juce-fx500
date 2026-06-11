cmake_minimum_required(VERSION 3.22)

project(SimulEffect500 VERSION 0.1.0 LANGUAGES C CXX)

option(SE500_BUILD_STANDALONE "Build the optional standalone plugin target" OFF)
option(SE500_BUILD_TESTS "Build local preset and DSP tests" ON)
set(SE500_JUCE_TAG "8.0.8" CACHE STRING "JUCE git tag to fetch when JUCE_DIR is not provided")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(JUCE_COPY_PLUGIN_AFTER_BUILD OFF CACHE BOOL "Do not install built plugins globally" FORCE)
set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "Disable JUCE examples" FORCE)
set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "Disable JUCE extras" FORCE)

include(FetchContent)

if(DEFINED JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
    add_subdirectory("${JUCE_DIR}" JUCE)
else()
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG ${SE500_JUCE_TAG}
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

set(SE500_FORMATS VST3)
if(SE500_BUILD_STANDALONE)
    list(APPEND SE500_FORMATS Standalone)
endif()

juce_add_plugin(SimulEffect500
    PRODUCT_NAME "Simul-Effect 500"
    PLUGIN_NAME "Simul-Effect 500"
    COMPANY_NAME "Independent DSP"
    BUNDLE_ID "com.independentdsp.simuleffect500"
    VERSION ${PROJECT_VERSION}
    FORMATS ${SE500_FORMATS}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    PLUGIN_MANUFACTURER_CODE Idsp
    PLUGIN_CODE Se50
    VST3_CATEGORIES Fx
    DESCRIPTION "Independent FX500-style simul-effect recreation"
)

target_sources(SimulEffect500
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/dsp/CompressorStage.cpp
        Source/dsp/CompressorStage.h
        Source/dsp/DelayLines.h
        Source/dsp/DistortionStage.cpp
        Source/dsp/DistortionStage.h
        Source/dsp/EQStage.cpp
        Source/dsp/EQStage.h
        Source/dsp/ModulationStage.cpp
        Source/dsp/ModulationStage.h
        Source/dsp/ParameterSmoothers.h
        Source/dsp/ReverbDelayStage.cpp
        Source/dsp/ReverbDelayStage.h
        Source/dsp/VintageIO.cpp
        Source/dsp/VintageIO.h
        Source/presets/PresetData.cpp
        Source/presets/PresetData.h
        Source/presets/PresetManager.cpp
        Source/presets/PresetManager.h
        Source/ui/EditorViewComponent.cpp
        Source/ui/EditorViewComponent.h
        Source/ui/FrontPanelComponent.cpp
        Source/ui/FrontPanelComponent.h
        Source/ui/LCDComponent.cpp
        Source/ui/LCDComponent.h
        Source/ui/LedButton.cpp
        Source/ui/LedButton.h
)

target_include_directories(SimulEffect500 PRIVATE Source)

target_compile_definitions(SimulEffect500
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SimulEffect500
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

if(SE500_BUILD_TESTS)
    enable_testing()

    add_executable(SimulEffect500Tests
        Tests/PresetDataTests.cpp
        Tests/DSPRangeTests.cpp
        Source/dsp/CompressorStage.cpp
        Source/dsp/DistortionStage.cpp
        Source/dsp/EQStage.cpp
        Source/dsp/ModulationStage.cpp
        Source/dsp/ReverbDelayStage.cpp
        Source/dsp/VintageIO.cpp
        Source/presets/PresetData.cpp
        Source/presets/PresetManager.cpp
    )

    target_include_directories(SimulEffect500Tests PRIVATE Source)
    target_compile_definitions(SimulEffect500Tests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
    target_link_libraries(SimulEffect500Tests
        PRIVATE
            juce::juce_audio_basics
            juce::juce_audio_processors
            juce::juce_dsp
            juce::juce_events
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags
    )

    add_test(NAME SimulEffect500Tests COMMAND SimulEffect500Tests)
endif()
