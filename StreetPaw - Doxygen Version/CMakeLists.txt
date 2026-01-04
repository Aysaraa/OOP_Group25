cmake_minimum_required(VERSION 3.16)

project(StreetPaw VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql Multimedia)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(StreetPaw
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        LoginWindow.h LoginWindow.cpp
                loginwindow.ui
                DatabaseManager.h DatabaseManager.cpp
                models/user.h models/user.cpp
                models/animal.h models/animal.cpp
                models/feedingspot.h models/feedingspot.cpp
                models/emergencycase.h models/emergencycase.cpp
                models/feedinglog.h models/feedinglog.cpp
                models/medicalrecord.h models/medicalrecord.cpp
                models/adoptionapplication.h models/adoptionapplication.cpp
                models/notification.h models/notification.cpp
                models/species.h models/species.cpp
                models/appointment.h models/appointment.cpp
                repositories/baserepository.h
                repositories/userrepository.h repositories/userrepository.cpp
                repositories/animalrepository.h repositories/animalrepository.cpp
                repositories/feedingrepository.h repositories/feedingrepository.cpp
                repositories/emergencyrepository.h repositories/emergencyrepository.cpp
                services/authservice.h services/authservice.cpp
                services/animalservice.h services/animalservice.cpp
                services/feedingservice.h services/feedingservice.cpp
                services/emergencyservice.h services/emergencyservice.cpp
                services/statsservice.h services/statsservice.cpp
                controllers/animalcontroller.h controllers/animalcontroller.cpp
                controllers/feedingcontroller.h controllers/feedingcontroller.cpp
                controllers/emergencycontroller.h controllers/emergencycontroller.cpp
                controllers/adoptioncontroller.h controllers/adoptioncontroller.cpp
                controllers/authcontroller.h controllers/authcontroller.cpp
                controllers/dashboardcontroller.h controllers/dashboardcontroller.cpp
                views/animalswidget.h views/animalswidget.cpp
                views/animaldialog.h views/animaldialog.cpp
                views/feedingwidget.h views/feedingwidget.cpp
                views/feedingspotdialog.h views/feedingspotdialog.cpp
                views/emergencywidget.h views/emergencywidget.cpp
                views/emergencydialog.h views/emergencydialog.cpp
                views/adoptionwidget.h views/adoptionwidget.cpp
                views/settingswidget.h views/settingswidget.cpp
                views/awarenesswidget.h views/awarenesswidget.cpp
                repositories/notificationrepository.h repositories/notificationrepository.cpp
                services/notificationservice.h services/notificationservice.cpp
                controllers/notificationcontroller.h controllers/notificationcontroller.cpp
                repositories/adoptionrepository.h repositories/adoptionrepository.cpp

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET StreetPaw APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(StreetPaw SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(StreetPaw
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(StreetPaw PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

target_link_libraries(StreetPaw PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::Multimedia
)

target_include_directories(StreetPaw PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/models
    ${CMAKE_SOURCE_DIR}/repositories
    ${CMAKE_SOURCE_DIR}/services
    ${CMAKE_SOURCE_DIR}/controllers
    ${CMAKE_SOURCE_DIR}/views
)



# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.StreetPaw)
endif()
set_target_properties(StreetPaw PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS StreetPaw
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(StreetPaw)
endif()
