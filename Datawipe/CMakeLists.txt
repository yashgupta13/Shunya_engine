cmake_minimum_required(VERSION 3.16)

project(DataWiping VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt packages
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Project source files
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    test1.cpp
    windows.h
    widows.cpp
    encryption.h
)

# Executable target
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(DataWiping
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        partitiondeletion.h
        Diskwiper.cpp
        ds.h
    )
else()
    if(ANDROID)
        add_library(DataWiping SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(DataWiping
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# Link Qt Widgets
target_link_libraries(DataWiping PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# ---------------- OpenSSL Integration ----------------
set(OPENSSL_ROOT_DIR "C:/OpenSSL-Win64")
set(OPENSSL_INCLUDE_DIR "${OPENSSL_ROOT_DIR}/include")

# Choose runtime folder (DLL runtime = MD / MDd)
if(CMAKE_BUILD_TYPE MATCHES Debug)
    set(OPENSSL_LIB_DIR "${OPENSSL_ROOT_DIR}/lib/VC/x64/MDd")
    set(OPENSSL_SSL_LIB "${OPENSSL_LIB_DIR}/libssl.lib")
    set(OPENSSL_CRYPTO_LIB "${OPENSSL_LIB_DIR}/libcrypto.lib")
else()
    set(OPENSSL_LIB_DIR "${OPENSSL_ROOT_DIR}/lib/VC/x64/MD")
    set(OPENSSL_SSL_LIB "${OPENSSL_LIB_DIR}/libssl.lib")
    set(OPENSSL_CRYPTO_LIB "${OPENSSL_LIB_DIR}/libcrypto.lib")
endif()

# Add headers & libs
target_include_directories(DataWiping PRIVATE ${OPENSSL_INCLUDE_DIR})
target_link_directories(DataWiping PRIVATE ${OPENSSL_LIB_DIR})
target_link_libraries(DataWiping PRIVATE ${OPENSSL_SSL_LIB} ${OPENSSL_CRYPTO_LIB})

# Copy OpenSSL DLLs to build folder
add_custom_command(TARGET DataWiping POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${OPENSSL_ROOT_DIR}/bin/libcrypto-3-x64.dll"
    $<TARGET_FILE_DIR:DataWiping>)
add_custom_command(TARGET DataWiping POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${OPENSSL_ROOT_DIR}/bin/libssl-3-x64.dll"
    $<TARGET_FILE_DIR:DataWiping>)

# ------------------------------------------------------

# macOS/iOS bundle settings (optional)
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.DataWiping)
endif()
set_target_properties(DataWiping PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS DataWiping
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(DataWiping)
endif()
# cmake_minimum_required(VERSION 3.16)

# project(DataWiping VERSION 0.1 LANGUAGES CXX)

# set(CMAKE_AUTOUIC ON)
# set(CMAKE_AUTOMOC ON)
# set(CMAKE_AUTORCC ON)

# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
# find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# set(PROJECT_SOURCES
#     main.cpp
#     mainwindow.cpp
#     mainwindow.h
#     mainwindow.ui
#     partitiondeletion.cpp
#     partitiondeletion.h
# )

# if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
#     qt_add_executable(DataWiping
#         MANUAL_FINALIZATION
#         ${PROJECT_SOURCES}
#     )
# else()
#     add_executable(DataWiping
#         ${PROJECT_SOURCES}
#     )
# endif()

# target_link_libraries(DataWiping PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# set(OPENSSL_ROOT_DIR "C:/OpenSSL-Win64")
# set(OPENSSL_INCLUDE_DIR "${OPENSSL_ROOT_DIR}/include")

# if(CMAKE_BUILD_TYPE MATCHES Debug)
#     set(OPENSSL_LIB_DIR "${OPENSSL_ROOT_DIR}/lib/VC/x64/MDd")
# else()
#     set(OPENSSL_LIB_DIR "${OPENSSL_ROOT_DIR}/lib/VC/x64/MD")
# endif()

# set(OPENSSL_SSL_LIB "${OPENSSL_LIB_DIR}/libssl.lib")
# set(OPENSSL_CRYPTO_LIB "${OPENSSL_LIB_DIR}/libcrypto.lib")

# target_include_directories(DataWiping PRIVATE ${OPENSSL_INCLUDE_DIR})
# target_link_directories(DataWiping PRIVATE ${OPENSSL_LIB_DIR})
# target_link_libraries(DataWiping PRIVATE ${OPENSSL_SSL_LIB} ${OPENSSL_CRYPTO_LIB})

# add_custom_command(TARGET DataWiping POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     "${OPENSSL_ROOT_DIR}/bin/libcrypto-3-x64.dll"
#     $<TARGET_FILE_DIR:DataWiping>)

# add_custom_command(TARGET DataWiping POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     "${OPENSSL_ROOT_DIR}/bin/libssl-3-x64.dll"
#     $<TARGET_FILE_DIR:DataWiping>)

# set_target_properties(DataWiping PROPERTIES
#     WIN32_EXECUTABLE TRUE
# )

# if(QT_VERSION_MAJOR EQUAL 6)
#     qt_finalize_executable(DataWiping)
# endif()
