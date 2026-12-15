cmake_minimum_required(VERSION 4.0)

include(GNUInstallDirs)

####################
# Compile and install the HTML manual.

find_program(XMLTO_EXECUTABLE NAMES xmlto REQUIRED)

set(SYNAPTIC_XML "${CMAKE_CURRENT_SOURCE_DIR}/C/synaptic.xml")
set(SYNAPTIC_CSS "${CMAKE_CURRENT_SOURCE_DIR}/synaptic.css")
set(SYNAPTIC_XSL "${CMAKE_CURRENT_SOURCE_DIR}/synaptic.xsl")
set(HTML_DIR "${CMAKE_CURRENT_BINARY_DIR}/html")
set(HTML_FILE "${HTML_DIR}/synaptic.html")

file(GLOB_RECURSE HTML_FIGURES LIST_DIRECTORIES false CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/C/figures/*")

add_custom_command(
  OUTPUT "${HTML_FILE}" "${HTML_DIR}"
  DEPENDS "${XMLTO_EXECUTABLE}" ${SYNAPTIC_XML} ${SYNAPTIC_CSS} ${SYNAPTIC_XSL} ${HTML_FIGURES}
  COMMAND "${CMAKE_COMMAND}" -E make_directory "${HTML_DIR}"
  COMMAND "${XMLTO_EXECUTABLE}" xhtml-nochunks --skip-validation -o ${HTML_DIR} ${SYNAPTIC_XML} -m ${SYNAPTIC_XSL}
  COMMAND rm -f ${HTML_DIR}/synaptic.proc
  COMMENT "Generating the html manual"
  VERBATIM
)

install(DIRECTORY "${HTML_DIR}" DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}")
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/C/figures" DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}/html")
install(FILES "${SYNAPTIC_CSS}" DESTINATION "${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME}/html")

add_custom_target(build_help ALL DEPENDS "${HTML_FILE}" COMMENT "Compiling the help files")

####################
