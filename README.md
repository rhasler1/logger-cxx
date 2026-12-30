# Example CMakeLists.txt

```
cmake_minimum_required(VERSION 3.20)

project(game LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    logger
    GIT_REPOSITORY https://github.com/rhasler1/logger-cxx.git
    GIT_TAG        v1.0.0
)

FetchContent_MakeAvailable(logger)

add_executable(game
    src/main.cxx
)

target_link_libraries(game
    PRIVATE
        logger::logger
)
```

