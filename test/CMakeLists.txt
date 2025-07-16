
set(Boost_USE_STATIC_LIBS OFF)
find_package (Boost REQUIRED COMPONENTS unit_test_framework CONFIG)
include_directories (.. ${Boost_INCLUDE_DIRS})

add_executable(test_timeutil test_timeutil.cpp ../timeutil.hpp ../timeutil.cpp)
target_link_libraries (test_timeutil ${Boost_LIBRARIES})

add_test(NAME test_timeutil COMMAND test_timeutil)

include(CTest)