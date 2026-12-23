# Puts the game into the archive that people download. Run "cpack" in the build
# folder to make one.
install(TARGETS chess2d RUNTIME DESTINATION .)
install(FILES "${PROJECT_SOURCE_DIR}/packaging/README.txt" DESTINATION .)
install(FILES "${PROJECT_SOURCE_DIR}/LICENSE"
  DESTINATION . RENAME LICENSE.txt)

# The licences of the libraries inside the executable ask to be passed on.
install(DIRECTORY "${PROJECT_SOURCE_DIR}/packaging/licenses" DESTINATION .)
install(FILES "${glfw_SOURCE_DIR}/LICENSE.md"
  DESTINATION licenses RENAME glfw.txt)
install(FILES "${imgui_SOURCE_DIR}/LICENSE.txt"
  DESTINATION licenses RENAME dear-imgui.txt)

string(TOLOWER
  "${PROJECT_NAME}-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}"
  CPACK_PACKAGE_FILE_NAME)
if(WIN32)
  set(CPACK_GENERATOR ZIP)
else()
  set(CPACK_GENERATOR TGZ)
endif()
set(CPACK_STRIP_FILES ON)
include(CPack)
