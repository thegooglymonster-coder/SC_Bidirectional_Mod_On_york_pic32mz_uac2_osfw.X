# The following variables contains the files used by the different stages of the build process.
set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assemble)
set_source_files_properties(${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assembleWithPreprocess)
set_source_files_properties(${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assembleWithPreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_assembleWithPreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/app/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/app/system.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/clk/clk.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/dma/dma.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/i2s/i2s.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/port/port.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/tmr/tmr.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/usb/usb_LL.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/usb/usb_PL.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../src/drivers/usb/usb_descriptors.c")
set_source_files_properties(${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile_cpp)
set_source_files_properties(${york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_compile_cpp} PROPERTIES LANGUAGE CXX)
set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_link)
set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_bin2hex)
set(york_pic32mz_uac2_osfw_default_default_XC32_FILE_TYPE_objcopy_lss)
set(york_pic32mz_uac2_osfw_default_image_name "default.elf")
set(york_pic32mz_uac2_osfw_default_image_base_name "default")

# The output directory of the final image.
set(york_pic32mz_uac2_osfw_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/york_pic32mz_uac2_osfw")

# The full path to the final image.
set(york_pic32mz_uac2_osfw_default_full_path_to_image ${york_pic32mz_uac2_osfw_default_output_dir}/${york_pic32mz_uac2_osfw_default_image_name})
