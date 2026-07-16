add_executable(DAE_Exam WIN32
    AbstractGame.cpp
    DAE_Exam.cpp
    Eye.cpp
    GameEngine.cpp
    GameWinMain.cpp
    DAE_Exam.rc
)
target_link_libraries(DAE_Exam PRIVATE msimg32 winmm d2d1 windowscodecs dwrite)
