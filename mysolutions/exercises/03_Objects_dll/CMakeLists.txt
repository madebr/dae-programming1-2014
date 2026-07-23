add_library(03_Objects_dll SHARED
    Control.cpp
#    GameEngine.cpp
    ObjectsAdd1.cpp
    ObjectsAdd2.cpp
    Objects.cpp
    ObjectsFactory.cpp
    ObjectsHandsOn.cpp
    ObjectsHome1.cpp
    ObjectsLab1.cpp
    ObjectsAll.rc
)
target_include_directories(03_Objects_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(03_Objects_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(03_Objects_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 03_Objects_dll PROPERTY DEFINE_SYMBOL OBJECTS_EXPORT)
set_property(TARGET 03_Objects_dll PROPERTY PREFIX "")
set_property(TARGET 03_Objects_dll PROPERTY OUTPUT_NAME "03_Objects")
set_property(TARGET 03_Objects_dll PROPERTY PDB_NAME "03_Objects_dll")
