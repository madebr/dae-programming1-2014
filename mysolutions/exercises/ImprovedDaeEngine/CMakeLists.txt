add_library(ImprovedDaeEngine SHARED
    AbstractGame.cpp
    AbstractGameFactory.cpp
    AbstractGameFactory.h
    AbstractGame.h
    big.ico
    ButtonWidget.cpp
    ButtonWidget.h
    CMakeLists.txt
    FpsWidget.cpp
    FpsWidget.h
    GameEngine.cpp
    GameEngine.h
    GameWidgetContainer.cpp
    GameWidgetContainer.h
    GameWidget.cpp
    GameWidget.h
    GameWinMain.cpp
    GameWinMain.h
    ImprovedAbstractGame.cpp
    ImprovedAbstractGame.h
    ImprovedDaeEngine.cpp
    ImprovedDaeEngine.h
    ImprovedDaeEngine.rc
    InputWidget.cpp
    InputWidget.h
    OverlayWidget.cpp
    OverlayWidget.h
    EngineResource.h
    ResourceType.h
    small.ico
    SpaceWidget.cpp
    SpaceWidget.h
    StretchWidget.cpp
    StretchWidget.h
    TextBoxLimiter.cpp
    TextBoxLimiter.h
    TextBoxWidget.cpp
    TextBoxWidget.h
    TxtWidget.cpp
    TxtWidget.h
)
target_include_directories(ImprovedDaeEngine PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
target_link_libraries(ImprovedDaeEngine PRIVATE msimg32 winmm d2d1 windowscodecs dwrite)
set_property(TARGET ImprovedDaeEngine PROPERTY DEFINE_SYMBOL IMPROVEDDAEENGINEDLL_EXPORTS)
set_property(TARGET ImprovedDaeEngine PROPERTY PREFIX "")

add_library(ImprovedDaeEngine_Headers INTERFACE)
target_include_directories(ImprovedDaeEngine_Headers INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>")
