
add_library(preferance INTERFACE)

target_sources(
    preferance
    INTERFACE
        FILE_SET HEADERS
        BASE_DIRS "include"
        FILES "include/preferance.hpp"
)

if(ENABLE_TESTING)
  add_executable(preftests "test/preferance.test.cpp")
  target_link_libraries(preftests PRIVATE preferance grtest)
  grtest_discover_tests(preftests)
endif()
