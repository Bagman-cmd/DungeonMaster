cmake_minimum_required(VERSION 3.22)
project(DUNGEON_MASTER VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MINGW)
    add_compile_options(-Wa,-mbig-obj)
    add_link_options(-static)
    set(ABYSSAL_MINGW_WINLIBS
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid
        wininet ws2_32 version shlwapi winmm imm32 comctl32 dwmapi vfw32 dbghelp
        dwrite d2d1 dxgi d3d11 dcomp dxguid rpcrt4 uiautomationcore sapi dsound ksuser setupapi bcrypt)
endif()

add_subdirectory(third_party/JUCE)

juce_add_binary_data(AbyssalAssets SOURCES
    Assets/Images/cathedral_bg.png
    Assets/Samples/01_medieval_bells.wav
    Assets/Samples/02_church_organ.wav
    Assets/Samples/03_harpsichord.wav
    Assets/Samples/04_ancient_piano.wav
    Assets/Samples/05_choir_textures.wav
    Assets/Samples/06_wind.wav
    Assets/Samples/07_thunder.wav
    Assets/Samples/08_rain.wav
    Assets/Samples/09_fire.wav
    Assets/Samples/10_stone_ambience.wav
    Assets/Samples/11_metallic_impacts.wav
    Assets/Samples/12_distant_drones.wav
    Assets/Samples/13_creaking_doors.wav
    Assets/Samples/14_dark_atmospheric_textures.wav
    Assets/Samples/15_medieval_lute.wav
    Assets/Samples/16_ancient_harp.wav
    Assets/Samples/17_wooden_recorder.wav
    Assets/Samples/18_harmonium.wav
    Assets/Samples/19_dulcimer_psaltery.wav
    Assets/Samples/20_hurdy_gurdy.wav
    Assets/IRs/abandoned_cathedral_ir.wav
    Assets/IRs/underground_crypt_ir.wav
    Assets/IRs/ancient_monastery_ir.wav
)

juce_add_plugin(DUNGEON_MASTER
    COMPANY_NAME "Abyssal Audio"
    BUNDLE_ID "com.abyssalaudio.dungeonmaster"
    PLUGIN_MANUFACTURER_CODE Abys
    PLUGIN_CODE Abys
    FORMATS VST3 Standalone
    PRODUCT_NAME "DUNGEON MASTER"
    PLUGIN_NAME "DUNGEON MASTER"
    DESCRIPTION "DUNGEON MASTER — Dark Dungeon Synthesizer & Medieval Instrument"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(DUNGEON_MASTER PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_include_directories(DUNGEON_MASTER PRIVATE
    Source
)

target_compile_definitions(DUNGEON_MASTER PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_USE_WINDOWS_MEDIA_FORMAT=0
)

target_link_libraries(DUNGEON_MASTER
    PRIVATE
        AbyssalAssets
        juce::juce_audio_utils
        juce::juce_dsp
        ${ABYSSAL_MINGW_WINLIBS}
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

# Standalone C++ verification & audio test suite
juce_add_console_app(abyssal_tests PRODUCT_NAME "abyssal_tests")

target_sources(abyssal_tests PRIVATE
    Tests/AbyssalTests.cpp
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_include_directories(abyssal_tests PRIVATE
    Source
)

target_compile_definitions(abyssal_tests PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_USE_WINDOWS_MEDIA_FORMAT=0
    JUCE_PLUGINHOST_VST3=1
    JucePlugin_Name="DUNGEON MASTER"
)

target_link_libraries(abyssal_tests PRIVATE
    AbyssalAssets
    juce::juce_audio_utils
    juce::juce_dsp
    ${ABYSSAL_MINGW_WINLIBS}
    juce::juce_recommended_config_flags
)
