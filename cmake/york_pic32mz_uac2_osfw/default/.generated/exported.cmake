set(DEPENDENT_MP_BIN2HEXyork_pic32mz_uac2_osfw_default_7vPEj4_I "c:/Program Files/Microchip/xc32/v4.35/bin/xc32-bin2hex.exe")
set(DEPENDENT_DEPENDENT_TARGET_ELFyork_pic32mz_uac2_osfw_default_7vPEj4_I ${CMAKE_CURRENT_LIST_DIR}/../../../../out/york_pic32mz_uac2_osfw/default.elf)
set(DEPENDENT_TARGET_DIRyork_pic32mz_uac2_osfw_default_7vPEj4_I ${CMAKE_CURRENT_LIST_DIR}/../../../../out/york_pic32mz_uac2_osfw)
set(DEPENDENT_BYPRODUCTSyork_pic32mz_uac2_osfw_default_7vPEj4_I ${DEPENDENT_TARGET_DIRyork_pic32mz_uac2_osfw_default_7vPEj4_I}/${sourceFileNameyork_pic32mz_uac2_osfw_default_7vPEj4_I}.c)
add_custom_command(
    OUTPUT ${DEPENDENT_TARGET_DIRyork_pic32mz_uac2_osfw_default_7vPEj4_I}/${sourceFileNameyork_pic32mz_uac2_osfw_default_7vPEj4_I}.c
    COMMAND ${DEPENDENT_MP_BIN2HEXyork_pic32mz_uac2_osfw_default_7vPEj4_I} --image ${DEPENDENT_DEPENDENT_TARGET_ELFyork_pic32mz_uac2_osfw_default_7vPEj4_I} --image-generated-c ${sourceFileNameyork_pic32mz_uac2_osfw_default_7vPEj4_I}.c --image-generated-h ${sourceFileNameyork_pic32mz_uac2_osfw_default_7vPEj4_I}.h --image-copy-mode ${modeyork_pic32mz_uac2_osfw_default_7vPEj4_I} --image-offset ${addressyork_pic32mz_uac2_osfw_default_7vPEj4_I} 
    WORKING_DIRECTORY ${DEPENDENT_TARGET_DIRyork_pic32mz_uac2_osfw_default_7vPEj4_I}
    DEPENDS ${DEPENDENT_DEPENDENT_TARGET_ELFyork_pic32mz_uac2_osfw_default_7vPEj4_I})
add_custom_target(
    dependent_produced_source_artifactyork_pic32mz_uac2_osfw_default_7vPEj4_I 
    DEPENDS ${DEPENDENT_TARGET_DIRyork_pic32mz_uac2_osfw_default_7vPEj4_I}/${sourceFileNameyork_pic32mz_uac2_osfw_default_7vPEj4_I}.c
    )
