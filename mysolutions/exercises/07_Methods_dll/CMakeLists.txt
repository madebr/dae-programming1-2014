add_library(07_Methods_dll SHARED
    DrawDotGrid.cpp
    DrawLinearGradient.cpp
    DrawMeasurer.cpp
    DrawQuadrangle.cpp
    DrawRadialGradient.cpp
    DrawSquares.cpp
    DrawThreeTriangles.cpp
    DrawTriangles.cpp
    MethodsAdd1.cpp
    MethodsAdd2.cpp
    Methods.cpp
    MethodsFactory.cpp
    MethodsHandsOn.cpp
    MethodsHome1.cpp
    MethodsHome2.cpp
    MethodsLab1.cpp
    Sprite.cpp
    Resource.rc
)
target_include_directories(07_Methods_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(07_Methods_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(07_Methods_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 07_Methods_dll PROPERTY DEFINE_SYMBOL METHODS_EXPORT)
set_property(TARGET 07_Methods_dll PROPERTY PREFIX "")
set_property(TARGET 07_Methods_dll PROPERTY OUTPUT_NAME "07_Methods")
set_property(TARGET 07_Methods PROPERTY PDB_NAME "07_Methods")
