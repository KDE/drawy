# SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-2-Clause
install(PROGRAMS org.kde.drawy.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES org.kde.drawy.metainfo.xml DESTINATION ${KDE_INSTALL_METAINFODIR})
install(FILES application-x-drawy.xml DESTINATION ${KDE_INSTALL_MIMEDIR})
if(HAVE_TEXT_AUTOGENERATE_MCP_PROTOCOL)
    install(PROGRAMS org.kde.drawy.mcpserver.desktop DESTINATION ${KDE_INSTALL_DATAROOTDIR}/mcp-servers)
endif()
update_xdg_mimetypes(${KDE_INSTALL_MIMEDIR})
