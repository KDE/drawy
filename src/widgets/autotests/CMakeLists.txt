# SPDX-FileCopyrightText: 2025 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_definitions(-DDRAWY_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
add_definitions(-DDRAWY_BINARY_DATA_DIR="${CMAKE_CURRENT_BINARY_DIR}/data")

if(ENABLE_PCH)
    file(GENERATE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/empty_pch.cpp CONTENT "/*empty file*/")
    file(
        GENERATE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/libdrawywidgets_pch.h
        CONTENT
            "#pragma once\n
        #include <QObject>\n
        #include <QTest>\n
        #include <QJsonDocument>\n
        #include <QJsonObject>\n
        #include <QSignalSpy>\n"
    )
    add_library(libdrawywidgets_test_pch STATIC ${CMAKE_CURRENT_BINARY_DIR}/empty_pch.cpp)
    target_precompile_headers(libdrawywidgets_test_pch PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/libdrawywidgets_pch.h)
    target_link_libraries(
        libdrawywidgets_test_pch
        libdrawywidgets
        drawywidgetshelper
        Qt::Test
    )
endif()

add_library(drawywidgetshelper STATIC)
target_sources(
    drawywidgetshelper
    PRIVATE
        drawy_autotest_helper.cpp
        drawy_autotest_helper.hpp
)
target_link_libraries(
    drawywidgetshelper
    Qt::Test
    Qt::Core
)

macro(add_drawy_unittest _source)
    get_filename_component(_name ${_source} NAME_WE)
    ecm_add_test(${_source} ${_name}.hpp TEST_NAME ${_name}
        LINK_LIBRARIES Qt::Test libdrawywidgets Qt::Widgets drawywidgetshelper
    )
endmacro()

add_drawy_unittest(drawycommandlineparsertest.cpp)
add_drawy_unittest(saveasjobtest.cpp)
add_drawy_unittest(serializejobtest.cpp)
add_drawy_unittest(buttonactionswidgettest.cpp)
add_drawy_unittest(stokestylewidgettest.cpp)
add_drawy_unittest(opacitywidgettest.cpp)
add_drawy_unittest(propertymanagertest.cpp)
add_drawy_unittest(rectangletooltest.cpp)
add_drawy_unittest(arrowtooltest.cpp)
add_drawy_unittest(ellipsetooltest.cpp)
add_drawy_unittest(linetooltest.cpp)
add_drawy_unittest(diamondtooltest.cpp)
add_drawy_unittest(alignmentwidgettest.cpp)
add_drawy_unittest(textalignmentwidgettest.cpp)
add_drawy_unittest(liststylewidgettest.cpp)
add_drawy_unittest(autosavejobutiltest.cpp)
add_drawy_unittest(fontstylewidgettest.cpp)
add_drawy_unittest(restoreautosavejobtest.cpp)
add_drawy_unittest(configuregeneralwidgettest.cpp)
add_drawy_unittest(zenmodewidgettest.cpp)
add_drawy_unittest(selectiontooltest.cpp)
add_drawy_unittest(backgroundstylewidgettest.cpp)
add_drawy_unittest(fontfamilywidgettest.cpp)
add_drawy_unittest(commandhistorytest.cpp)
add_drawy_unittest(orderedlisttest.cpp)
add_drawy_unittest(svgexporttest.cpp)
add_drawy_unittest(imagetooltest.cpp)
add_drawy_unittest(pagetest.cpp)
add_drawy_unittest(pagemanagertest.cpp)
add_drawy_unittest(pagemodeltest.cpp)
set_tests_properties(
    svgexporttest
    PROPERTIES
        ENVIRONMENT
            "LSAN_OPTIONS=suppressions=${CMAKE_SOURCE_DIR}/sanitizers.supp"
)

add_drawy_unittest(cornerrectangletypewidgettest.cpp)
add_drawy_unittest(customelementswidgettest.cpp)
add_drawy_unittest(customelementslistviewtest.cpp)
if(HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL)
    add_drawy_unittest(configureservermcpwidgettest.cpp)
    add_drawy_unittest(pagetoolstest.cpp)
endif()
