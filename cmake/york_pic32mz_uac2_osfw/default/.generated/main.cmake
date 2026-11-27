include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(york_pic32mz_uac2_osfw_default_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix s, for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assemble)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_assemble OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assemble})
    york_pic32mz_uac2_osfw_default_default_XC32_assemble_rule(york_pic32mz_uac2_osfw_default_default_XC32_assemble)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_assemble>")

endif()

# Handle files with suffix S, for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assembleWithPreprocess)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_assembleWithPreprocess OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assembleWithPreprocess})
    york_pic32mz_uac2_osfw_default_default_XC32_assembleWithPreprocess_rule(york_pic32mz_uac2_osfw_default_default_XC32_assembleWithPreprocess)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_assembleWithPreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_compile OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile})
    york_pic32mz_uac2_osfw_default_default_XC32_compile_rule(york_pic32mz_uac2_osfw_default_default_XC32_compile)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_compile>")

endif()

# Handle files with suffix cpp, for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile_cpp)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_compile_cpp OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile_cpp})
    york_pic32mz_uac2_osfw_default_default_XC32_compile_cpp_rule(york_pic32mz_uac2_osfw_default_default_XC32_compile_cpp)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_compile_cpp>")

endif()

# Handle files with suffix [cC], for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_dependentObject)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_dependentObject OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_dependentObject})
    york_pic32mz_uac2_osfw_default_default_XC32_dependentObject_rule(york_pic32mz_uac2_osfw_default_default_XC32_dependentObject)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_dependentObject>")

endif()

# Handle files with suffix elf, for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_bin2hex)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_bin2hex OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_bin2hex})
    york_pic32mz_uac2_osfw_default_default_XC32_bin2hex_rule(york_pic32mz_uac2_osfw_default_default_XC32_bin2hex)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_bin2hex>")

endif()

# Handle files with suffix elf, for group default-XC32
if(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_objcopy_lss)
add_library(york_pic32mz_uac2_osfw_default_default_XC32_objcopy_lss OBJECT ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_objcopy_lss})
    york_pic32mz_uac2_osfw_default_default_XC32_objcopy_lss_rule(york_pic32mz_uac2_osfw_default_default_XC32_objcopy_lss)
    list(APPEND york_pic32mz_uac2_osfw_default_library_list "$<TARGET_OBJECTS:york_pic32mz_uac2_osfw_default_default_XC32_objcopy_lss>")

endif()


# Main target for this project
add_executable(york_pic32mz_uac2_osfw_default_image_7vPEj4_I ${york_pic32mz_uac2_osfw_default_library_list})

if(NOT CMAKE_HOST_WIN32)
    set_target_properties(york_pic32mz_uac2_osfw_default_image_7vPEj4_I PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${york_pic32mz_uac2_osfw_default_output_dir}")
endif()
set_target_properties(york_pic32mz_uac2_osfw_default_image_7vPEj4_I PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf")
target_link_libraries(york_pic32mz_uac2_osfw_default_image_7vPEj4_I PRIVATE ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_link})
# Add the link options from the rule file.
york_pic32mz_uac2_osfw_default_link_rule( york_pic32mz_uac2_osfw_default_image_7vPEj4_I)

# Call bin2hex function from the rule file
york_pic32mz_uac2_osfw_default_bin2hex_rule(york_pic32mz_uac2_osfw_default_image_7vPEj4_I)
if(CMAKE_HOST_WIN32)
    add_custom_command(
        TARGET york_pic32mz_uac2_osfw_default_image_7vPEj4_I
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory ${york_pic32mz_uac2_osfw_default_output_dir}
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:york_pic32mz_uac2_osfw_default_image_7vPEj4_I> ${york_pic32mz_uac2_osfw_default_output_dir}/${york_pic32mz_uac2_osfw_default_image_name}
        BYPRODUCTS ${york_pic32mz_uac2_osfw_default_output_dir}/${york_pic32mz_uac2_osfw_default_image_name}
        COMMENT "Copying elf to out location")
    set_property(
        TARGET york_pic32mz_uac2_osfw_default_image_7vPEj4_I
        APPEND PROPERTY ADDITIONAL_CLEAN_FILES
        ${york_pic32mz_uac2_osfw_default_output_dir}/${york_pic32mz_uac2_osfw_default_image_name})
endif()

#Add objcopy steps
york_pic32mz_uac2_osfw_default_objcopy_lss_rule(york_pic32mz_uac2_osfw_default_image_7vPEj4_I)

