add_library(01_Explore_dll SHARED
    AlphaDemonstration.cpp
    BelgianFlag.cpp
    ColorChart.cpp
    ColumnChart.cpp
    Dice.cpp
    DrawingLab.cpp
    Explore.cpp
    ExploreFactory.cpp
    ExploreHandsOn.cpp
    GameBoard.cpp
    House.cpp
    TrafficLight.cpp
)
target_include_directories(01_Explore_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(01_Explore_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(01_Explore_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 01_Explore_dll PROPERTY DEFINE_SYMBOL EXPLORE_EXPORT)
set_property(TARGET 01_Explore_dll PROPERTY PREFIX "")
set_property(TARGET 01_Explore_dll PROPERTY OUTPUT_NAME "01_Explore")
set_property(TARGET 01_Explore_dll PROPERTY PDB_NAME "01_Explore_dll")
