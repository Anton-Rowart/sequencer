{
  "targets": [
    {
      "target_name": "engine",
      "sources": [
        "native/engine.cpp",
        "vendor/rtmidi/RtMidi.cpp"
      ],
      "include_dirs": [
        "<!@(node -p \"require('node-addon-api').include\")",
        "vendor/link/include",
        "vendor/link/modules/asio-standalone/include",
        "vendor/rtmidi"
      ],
      "defines": [
        "NAPI_DISABLE_CPP_EXCEPTIONS",
        "ASIO_STANDALONE=1",
        "ASIO_NO_TYPEID=1",
        "ASIO_VERSION_NAMESPACE=link_asio"
      ],
      "conditions": [
        ["OS=='mac'", {
          "defines": [
            "LINK_PLATFORM_UNIX=1",
            "LINK_PLATFORM_MACOSX=1",
            "__MACOSX_CORE__"
          ],
          "libraries": [
            "-framework CoreMIDI",
            "-framework CoreAudio",
            "-framework CoreFoundation"
          ],
          "xcode_settings": {
            "CLANG_CXX_LANGUAGE_STANDARD": "c++17",
            "GCC_ENABLE_CPP_EXCEPTIONS": "YES"
          }
        }],
        ["OS=='win'", {
          "defines": [
            "LINK_PLATFORM_WINDOWS=1",
            "INCL_EXTRA_HTON_FUNCTIONS=1",
            "_WIN32_WINNT=0x0601",
            "__WINDOWS_MM__",
            "NOMINMAX"
          ],
          "libraries": [
            "ws2_32.lib",
            "iphlpapi.lib",
            "winmm.lib"
          ],
          "msvs_settings": {
            "VCCLCompilerTool": {
              "ExceptionHandling": 1,
              "AdditionalOptions": ["/std:c++17"]
            }
          }
        }]
      ]
    }
  ]
}