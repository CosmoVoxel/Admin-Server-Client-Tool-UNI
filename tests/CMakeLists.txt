add_executable(RequestBuilderTest RequestBuilderTest.cpp)

target_include_directories(RequestBuilderTest PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME RequestBuilderTest COMMAND RequestBuilderTest)
