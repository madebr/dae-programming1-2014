add_library(06_Iterations_dll SHARED
    Factorial.cpp
    IterationsAdd1.cpp
    IterationsAdd2.cpp
    Iterations.cpp
    IterationsFactory.cpp
    IterationsHandsOn.cpp
    IterationsHome1.cpp
    IterationsHome2.cpp
    IterationsLab1.cpp
    IterationsLab2.cpp
    LUT.cpp
    MatchesGame.cpp
    RandomEllipses.cpp
    SavingsAccount.cpp
    SpinningLines.cpp
    Spirals.cpp
    Squares.cpp
    Stairs.cpp
    SumOfNumbers.cpp
    WheelOfFortune.cpp
    WordReverse.cpp
    Iterations.rc
)
target_include_directories(06_Iterations_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(06_Iterations_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(06_Iterations_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 06_Iterations_dll PROPERTY DEFINE_SYMBOL ITERATIONS_EXPORT)
set_property(TARGET 06_Iterations_dll PROPERTY PREFIX "")
set_property(TARGET 06_Iterations_dll PROPERTY OUTPUT_NAME "06_Iterations")
set_property(TARGET 06_Iterations_dll PROPERTY PDB_NAME "06_Iterations_dll")
