cmake_minimum_required(VERSION 3.16)
project(BoardGamesGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Concurrent)

# ---- game logic (your original files, unchanged except small bug fixes) ----
set(GAME_FILES
    BoardGame_Framework.h
    MemoryGame.h            MemoryGame.cpp
    numerical-game.h        numerical-game.cpp
    InfinitlyBoard.h        InfinitlyBoard.cpp
    Four-in-a-row.h         Four-in-a-row.cpp
    SUS.h                   SUS.cpp
    DiamondGame.h           DiamondGame.cpp
    MisereGame.h            MisereGame.cpp
    fivebyfive.h            fivebyfive.cpp
    wordgame.h              wordgame.cpp
    Tic-Tac-Toe4.h          Tic-Tac-Toe4.cpp
    "Pyramid Tic-Tac-Toe.h" "Pyramid Tic-Tac-Toe.cpp"
)

# ---- GUI files ----
set(GUI_FILES
    main.cpp
    GameSession.h           GameCatalog.cpp
    MainWindow.h            MainWindow.cpp
    GamePage.h              GamePage.cpp
    GameIcon.h              GameIcon.cpp
)

qt_add_executable(BoardGamesGUI ${GAME_FILES} ${GUI_FILES})

target_link_libraries(BoardGamesGUI PRIVATE Qt6::Widgets Qt6::Concurrent)

set_target_properties(BoardGamesGUI PROPERTIES WIN32_EXECUTABLE ON)

# Word game reads dic.txt from the folder it runs in -> copy it next to the .exe
configure_file(${CMAKE_SOURCE_DIR}/dic.txt ${CMAKE_BINARY_DIR}/dic.txt COPYONLY)
