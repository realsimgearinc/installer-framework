qt_add_executable(installerbase
    tabcontroller.h
    installerbasecommons.h
    settingsdialog.h
    sdkapp.h
    commandlineinterface.h
    installerbase.h
    aboutapplicationdialog.h
    main.cpp
    installerbase.cpp
    tabcontroller.cpp
    installerbasecommons.cpp
    settingsdialog.cpp
    commandlineinterface.cpp
    aboutapplicationdialog.cpp
    settingsdialog.ui
)

set_target_properties(installerbase PROPERTIES AUTOMOC ON AUTOUIC ON)
target_include_directories(installerbase PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)
target_link_libraries(installerbase PRIVATE installer)

if(WIN32)
    target_sources(installerbase PRIVATE installerbase.rc)
    set_property(SOURCE installerbase.rc APPEND PROPERTY COMPILE_DEFINITIONS
        IFW_VERSION_WIN32=${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},0
        "IFW_VERSION_STR_WIN32=\"${PROJECT_VERSION}\\0\""
    )
    if(MSVC)
        target_link_options(installerbase PRIVATE /MANIFEST:NO)
    endif()
    qt_import_plugins(installerbase EXCLUDE_BY_TYPE qmltooling imageformats)
elseif(APPLE)
    qt_import_plugins(installerbase
        INCLUDE Qt6::QMinimalIntegrationPlugin
        EXCLUDE_BY_TYPE qmltooling
    )
else()
    qt_import_plugins(installerbase
        INCLUDE Qt6::QMinimalIntegrationPlugin
        EXCLUDE_BY_TYPE qmltooling imageformats
    )
endif()

install(TARGETS installerbase RUNTIME DESTINATION bin)
