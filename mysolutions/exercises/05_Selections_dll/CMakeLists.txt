add_library(05_Selections_dll SHARED
    BallPoints.cpp
    Bomb.cpp
    ChangeColorMouse.cpp
    DiceThrow.cpp
    ExamScores.cpp
    LargestOfTwo.cpp
    MonthOfTheYear.cpp
    MovingImages.cpp
    ResourceLibrary.cpp
    SecondsToDays.cpp
    SelectionsAdd1.cpp
    Selections.cpp
    SelectionsFactory.cpp
    SelectionsHandsOn.cpp
    SelectionsHome1.cpp
    SelectionsHome2.cpp
    SelectionsLab1.cpp
    SortTheNumbers.cpp
)
target_include_directories(05_Selections_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(05_Selections_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(05_Selections_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 05_Selections_dll PROPERTY DEFINE_SYMBOL SELECTIONS_EXPORT)
set_property(TARGET 05_Selections_dll PROPERTY PREFIX "")
set_property(TARGET 05_Selections_dll PROPERTY OUTPUT_NAME "05_Selections")
set_property(TARGET 05_Selections_dll PROPERTY PDB_NAME "05_Selections_dll")
