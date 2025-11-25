include(GoogleTest)

add_executable(unit_tests
    AppTests.cpp
    JwtTests.cpp
)

# Link against the main app logic. 
# Since App.cpp is in lib/, we can link the object file or create a library in the main CMakeLists.
# For now, we'll just include the source files directly or link if we made a library.
# In the main CMakeLists.txt, we didn't create a library target for App.cpp, we added it to the executable.
# To test it, it's better to make a library.
# But for now, let's just add the source file here too.

target_sources(unit_tests PRIVATE ${CMAKE_SOURCE_DIR}/lib/App.cpp)

target_link_libraries(unit_tests PRIVATE 
    GTest::gtest_main
    pthread
    OpenSSL::SSL 
    OpenSSL::Crypto
)

# Include directories
target_include_directories(unit_tests PRIVATE 
    ${CMAKE_SOURCE_DIR}/include 
    ${CMAKE_SOURCE_DIR}/build/_deps/crow-src/include
)

target_compile_definitions(unit_tests PRIVATE ASIO_STANDALONE ASIO_NO_DEPRECATED)

gtest_discover_tests(unit_tests)
