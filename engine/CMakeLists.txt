add_library(engine STATIC order_book.cpp)
set_target_properties(engine PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(engine PUBLIC include)
target_compile_definitions(engine PUBLIC EXCHANGE_VERSION="${PROJECT_VERSION}")

if(BUILD_TESTING)
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.17.0
        URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
    )
    FetchContent_MakeAvailable(googletest)
    add_executable(order_book_tests ../tests/order_book_test.cpp)
    target_link_libraries(order_book_tests PRIVATE engine GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(order_book_tests)
endif()
