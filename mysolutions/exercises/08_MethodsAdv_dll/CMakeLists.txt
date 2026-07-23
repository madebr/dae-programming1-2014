add_library(08_MethodsAdv_dll SHARED
    DebugMaxTextBox.cpp
    DrawColoredText.cpp
    DrawTriangleNumber.cpp
    FractalTree.cpp
    MaxTextBox.cpp
    MethodsAdvAdd1.cpp
    MethodsAdv.cpp
    MethodsAdvFactory.cpp
    MethodsAdvHandsOn.cpp
    MethodsAdvHome1.cpp
    MethodsAdvHome2.cpp
    MethodsAdvLab1.cpp
    MethodsAdvLab2.cpp
    RotatingPentagram.cpp
    Sierpinski.cpp
    TicTacToe.cpp
    MethodsAdv.rc
)
target_include_directories(08_MethodsAdv_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(08_MethodsAdv_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(08_MethodsAdv_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 08_MethodsAdv_dll PROPERTY DEFINE_SYMBOL METHODSADV_EXPORT)
set_property(TARGET 08_MethodsAdv_dll PROPERTY PREFIX "")
set_property(TARGET 08_MethodsAdv_dll PROPERTY OUTPUT_NAME "08_MethodsAdv")
set_property(TARGET 08_MethodsAdv_dll PROPERTY PDB_NAME "08_MethodsAdv")
