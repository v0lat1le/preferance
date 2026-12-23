cmake_minimum_required (VERSION 3.31)

project ("preferance" CXX)

option(ENABLE_TESTING "Enable Test Builds" ON)


if(ENABLE_TESTING)
  enable_testing()

  include(FetchContent)

  FetchContent_Declare(
      grtest
      GIT_REPOSITORY https://github.com/v0lat1le/grtest
      GIT_TAG        main
  )
  FetchContent_MakeAvailable(grtest)
endif()

add_subdirectory(libpreferance)
