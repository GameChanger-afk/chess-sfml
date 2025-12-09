cmake_minimum_required(VERSION 3.16)
project(ChessGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Путь к SFML
set(SFML_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SFML-2.6.1")

if(NOT EXISTS "${SFML_ROOT}/include/SFML")
    message(FATAL_ERROR "SFML not found at ${SFML_ROOT}")
endif()

include_directories("${SFML_ROOT}/include")
link_directories("${SFML_ROOT}/lib")

# Все исходники
add_executable(ChessGame
    src/main.cpp
    src/model/Board.cpp
    src/model/Piece.cpp
    src/model/PieceFactory.cpp
    src/controller/GameController.cpp
    src/controller/MoveValidator.cpp
    src/controller/AIPlayer.cpp
    src/controller/StockfishEngine.cpp
    src/view/SFMLRenderer.cpp
)

target_include_directories(ChessGame PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Линковка SFML (динамические библиотеки)
set(SFML_GRAPHICS_LIB $<$<CONFIG:Debug>:sfml-graphics-d>$<$<NOT:$<CONFIG:Debug>>:sfml-graphics>)
set(SFML_WINDOW_LIB   $<$<CONFIG:Debug>:sfml-window-d>$<$<NOT:$<CONFIG:Debug>>:sfml-window>)
set(SFML_SYSTEM_LIB   $<$<CONFIG:Debug>:sfml-system-d>$<$<NOT:$<CONFIG:Debug>>:sfml-system>)
set(SFML_MAIN_LIB     $<$<CONFIG:Debug>:sfml-main-d>$<$<NOT:$<CONFIG:Debug>>:sfml-main>)

target_link_libraries(ChessGame PRIVATE
    ${SFML_GRAPHICS_LIB}
    ${SFML_WINDOW_LIB}
    ${SFML_SYSTEM_LIB}
    ${SFML_MAIN_LIB}
)

# Копирование SFML .dll
file(GLOB SFML_DLLS "${SFML_ROOT}/bin/*.dll")
add_custom_command(TARGET ChessGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${SFML_DLLS}
    $<TARGET_FILE_DIR:ChessGame>
    COMMENT "Copying SFML DLLs..."
)

# Копирование assets (фигуры)
add_custom_command(TARGET ChessGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:ChessGame>/assets
    COMMENT "Copying assets to output directory..."
)

# Копирование движков (stockfish.exe)
add_custom_command(TARGET ChessGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/engines
        $<TARGET_FILE_DIR:ChessGame>/engines
    COMMENT "Copying engines to output directory..."
)