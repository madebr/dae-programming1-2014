add_library(04_Strings_dll SHARED
    Addition.cpp
    BetweenSpaces.cpp
    Calculator.cpp
    CashRegister.cpp
    ColorSquare.cpp
    Cutter.cpp
    DigitImage.cpp
    Exam.cpp
    Interest.cpp
    LetterImage.cpp
    StringFinder.cpp
    StringHome.cpp
    StringLab.cpp
    Strings.cpp
    StringsFactory.cpp
    StringsHandsOn.cpp
    StringAll.rc
)
target_include_directories(04_Strings_dll PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(04_Strings_dll PRIVATE ImprovedDaeEngine)
target_link_libraries(04_Strings_dll PUBLIC ImprovedDaeEngine_Headers)
set_property(TARGET 04_Strings_dll PROPERTY DEFINE_SYMBOL STRINGS_EXPORT)
set_property(TARGET 04_Strings_dll PROPERTY PREFIX "")
set_property(TARGET 04_Strings_dll PROPERTY OUTPUT_NAME "04_Strings")
set_property(TARGET 04_Strings_dll PROPERTY PDB_NAME "04_Strings_dll")
