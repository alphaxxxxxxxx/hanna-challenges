if(CMAKE_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_SYSTEM_NAME STREQUAL "Android")
  cmake_language(DEFER DIRECTORY ${CMAKE_SOURCE_DIR} CALL _strip_hanna_target())
  function(_strip_hanna_target)
    add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
      COMMAND ${CMAKE_STRIP} --strip-unneeded "$<TARGET_FILE:${COMPILE_ID}>")
  endfunction()
endif()
