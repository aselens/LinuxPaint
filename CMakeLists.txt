cmake_minimum_required(VERSION 3.16)

project(linux-paint
    VERSION 1.2.1
    DESCRIPTION "MS Paint clone for Linux"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets PrintSupport)

set(PAINT_SOURCES
    src/Language.cpp
    src/Document.cpp
    src/Canvas.cpp
    src/MainWindow.cpp
    src/Ribbon.cpp
    src/ColorArea.cpp
    src/LayersPanel.cpp
    src/Backdrop.cpp
    src/Icons.cpp
    src/Theme.cpp
    src/Dialogs.cpp
    src/tools/Tool.cpp
    src/tools/PaintTools.cpp
    src/tools/ShapeTool.cpp
    src/tools/SelectTool.cpp
    src/tools/TextTool.cpp
)

set(PAINT_HEADERS
    src/Document.h
    src/Canvas.h
    src/Language.h
    src/MainWindow.h
    src/Ribbon.h
    src/ColorArea.h
    src/LayersPanel.h
    src/Backdrop.h
    src/WallpaperData.h
    src/FluentIcons.h
    src/Icons.h
    src/LogoData.h
    src/Theme.h
    src/Dialogs.h
    src/tools/Tool.h
    src/tools/PaintTools.h
    src/tools/ShapeTool.h
    src/tools/SelectTool.h
    src/tools/TextTool.h
)

set(PAINT_TRANSLATIONS translations/paint_en.qm translations/paint_es.qm)
add_executable(linux-paint src/main.cpp ${PAINT_SOURCES} ${PAINT_HEADERS})
qt_add_resources(linux-paint translations PREFIX "/" FILES ${PAINT_TRANSLATIONS})

option(BUILD_TESTING "Build LinuxPaint tests" OFF)
if(BUILD_TESTING)
    enable_testing()
    add_executable(document-test tests/document.cpp src/Document.cpp)
    target_include_directories(document-test PRIVATE src)
    target_link_libraries(document-test PRIVATE Qt6::Gui)
    add_test(NAME large-png COMMAND document-test)

    add_executable(shape-test tests/shape.cpp src/Canvas.cpp src/Document.cpp
        src/tools/Tool.cpp src/tools/PaintTools.cpp src/tools/SelectTool.cpp
        src/tools/ShapeTool.cpp src/tools/TextTool.cpp)
    target_include_directories(shape-test PRIVATE src)
    target_link_libraries(shape-test PRIVATE Qt6::Widgets)
    add_test(NAME shape-edges COMMAND shape-test)
    set_tests_properties(shape-edges PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

    add_executable(interactions-test tests/interactions.cpp ${PAINT_SOURCES} ${PAINT_HEADERS})
    target_include_directories(interactions-test PRIVATE src)
    target_link_libraries(interactions-test PRIVATE Qt6::Widgets Qt6::PrintSupport)
    add_test(NAME interactions COMMAND interactions-test)
    set_tests_properties(interactions PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

    add_executable(language-test tests/language.cpp ${PAINT_SOURCES} ${PAINT_HEADERS})
    qt_add_resources(language-test test_translations PREFIX "/" FILES ${PAINT_TRANSLATIONS})
    target_include_directories(language-test PRIVATE src)
    target_link_libraries(language-test PRIVATE Qt6::Widgets Qt6::PrintSupport)
    foreach(lang en es)
        add_test(NAME language-${lang} COMMAND language-test ${lang})
        set_tests_properties(language-${lang} PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 15)
    endforeach()
endif()

target_include_directories(linux-paint PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Версия задаётся здесь одним местом и попадает в программу отсюда же:
# продублируй её в исходниках — и рано или поздно они разойдутся.
target_compile_definitions(linux-paint PRIVATE
    PAINT_VERSION="${PROJECT_VERSION}")

target_link_libraries(linux-paint PRIVATE
    Qt6::Widgets
    Qt6::PrintSupport)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(linux-paint PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

include(GNUInstallDirs)

install(TARGETS linux-paint
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# Файлы проекта редактируются на Windows и приезжают с переносами CRLF.
# Для .desktop и для сценариев пакета это фатально: лишний символ попадает
# в значение Exec= и в строку #!/bin/sh. Поэтому оба прогоняются через
# configure_file с принудительным переводом строк в unix-вид.
configure_file(resources/linux-paint.desktop
    ${CMAKE_CURRENT_BINARY_DIR}/linux-paint.desktop
    @ONLY NEWLINE_STYLE LF)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/linux-paint.desktop
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/applications)

# Тот же логотип, что вшит в бинарник, ставится и как значок приложения
# в системе — чтобы в меню и на панели задач была одна и та же картинка.
install(FILES logo.svg
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/scalable/apps
    RENAME linux-paint.svg)

# --- сборка deb-пакета ------------------------------------------------------
# Пакет собирается из тех же правил install() выше, отдельного описания
# содержимого не требуется.

set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_NAME "linux-paint")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VENDOR "Deontar")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "LinuxPaint - raster image editor")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/Deontar/LinuxPaint")

set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Deontar <Deontar@users.noreply.github.com>")
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "${CPACK_PACKAGE_HOMEPAGE_URL}")
# Только подробный текст: строку-заголовок Debian берёт из
# CPACK_PACKAGE_DESCRIPTION_SUMMARY и подставляет сам. Если повторить её
# здесь, в окне установщика описание задвоится.
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION
"A Paint-style raster editor for Linux: brushes with distinct textures,
 shapes with editable handles, selections, text, layers and the usual
 image operations. Built with Qt 6.")

# Имя файла в принятом Debian виде: linux-paint_1.2.0_amd64.deb
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)

# Зависимости от библиотек Qt вычисляются автоматически по самому бинарнику.
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)

# Эти модули загружаются во время работы и в бинарнике не упомянуты,
# поэтому автоматический разбор их не находит — указываем руками.
# Без qt6-qpa-plugins окно вообще не откроется, так что это жёсткая
# зависимость.
set(CPACK_DEBIAN_PACKAGE_DEPENDS "qt6-qpa-plugins, hicolor-icon-theme")

# А вот модуль отрисовки SVG нужен только для логотипа: без него программа
# работает и рисует запасной значок. В разных дистрибутивах он называется
# по-разному, и жёсткая зависимость на несуществующее имя сорвала бы всю
# установку — поэтому он в рекомендуемых.
set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "qt6-svg-plugins, qt6-translations-l10n")

# Сценарии обновляют кэши меню, значков и типов файлов после установки.
# Берём не исходные файлы, а их копии с unix-переносами строк.
configure_file(packaging/postinst ${CMAKE_CURRENT_BINARY_DIR}/packaging/postinst
    @ONLY NEWLINE_STYLE LF)
configure_file(packaging/postrm ${CMAKE_CURRENT_BINARY_DIR}/packaging/postrm
    @ONLY NEWLINE_STYLE LF)

set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA
    "${CMAKE_CURRENT_BINARY_DIR}/packaging/postinst"
    "${CMAKE_CURRENT_BINARY_DIR}/packaging/postrm")
# Сценариям нужен бит выполнения — иначе dpkg их не запустит.
set(CPACK_DEBIAN_PACKAGE_CONTROL_STRICT_PERMISSION TRUE)

include(CPack)

# --- сборка AppImage --------------------------------------------------------
# Отдельная цель: cmake --build <каталог сборки> --target appimage
# Собирает один файл, который несёт Qt внутри себя и потому не зависит от
# версии Qt в системе пользователя.

add_custom_target(appimage
    COMMAND ${CMAKE_COMMAND}
            -DBUILD_DIR=${CMAKE_BINARY_DIR}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/packaging/appimage.cmake
    DEPENDS linux-paint
    COMMENT "Сборка AppImage"
    VERBATIM)
