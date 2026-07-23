add_library(02_Variables_dll SHARED
    VariablesAdd1.cpp
    VariablesAdd2.cpp
    VariablesAdd3.cpp
    Variables.cpp
    VariablesFactory.cpp
    VariablesHome1.cpp
    VariablesHome2.cpp
)
target_include_directories(02_Variables_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(02_Variables_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(02_Variables_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 02_Variables_dll PROPERTY DEFINE_SYMBOL VARIABLES_EXPORT)
set_property(TARGET 02_Variables_dll PROPERTY PREFIX "")
set_property(TARGET 02_Variables_dll PROPERTY OUTPUT_NAME "02_Variables")
set_property(TARGET 02_Variables_dll PROPERTY PDB_NAME "02_Variables_dll")
