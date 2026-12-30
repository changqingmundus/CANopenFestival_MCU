# The following variables contains the files used by the different stages of the build process.
set(CANopenFestival_MCU_default_default_XC16_FILE_TYPE_assemble
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/flash/src/flash_asm.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/dmt_asm.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/where_was_i.s")
set_source_files_properties(${CANopenFestival_MCU_default_default_XC16_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${CANopenFestival_MCU_default_default_XC16_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(CANopenFestival_MCU_default_default_XC16_FILE_TYPE_assemblePreproc)
set_source_files_properties(${CANopenFestival_MCU_default_default_XC16_FILE_TYPE_assemblePreproc} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${CANopenFestival_MCU_default_default_XC16_FILE_TYPE_assemblePreproc})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(CANopenFestival_MCU_default_default_XC16_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/driver/src/cleardata.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/driver/src/encoder.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/driver/src/factoryconfig.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/driver/src/tca9555.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/hardware/src/can_drv.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/hardware/src/timer_drv.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/can/src/can1.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/dee/src/dee.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/flash/src/flash.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/spi_host/src/spi1.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/clock.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/config_bits.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/dmt.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/interrupt.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/pins.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/reset.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/system.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/system/src/traps.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/timer/src/delay.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/timer/src/sccp1.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/mcc_generated_files/timer/src/sccp2.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/sensorconfig/MU_Series/src/mu_1sf_driver.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/sensorconfig/PVL_MT_Series/src/pvl.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../CANopenFestival.mcc/sensorconfig/PZ_Series/src/pz_1sf_driver.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/dictionary/Encoder_Slave.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/dcf.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/emcy.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/lifegrd.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/lss.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/nmtMaster.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/nmtSlave.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/objacces.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/pdo.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/sdo.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/states.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/sync.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Mongo_CanFestival/src/timer.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../main.c")
set_source_files_properties(${CANopenFestival_MCU_default_default_XC16_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(CANopenFestival_MCU_default_default_XC16_FILE_TYPE_link)
set(CANopenFestival_MCU_default_default_XC16_FILE_TYPE_bin2hex)
set(CANopenFestival_MCU_default_default_XC16_FILE_TYPE_objcopy_lss)
set(CANopenFestival_MCU_default_image_name "default.elf")
set(CANopenFestival_MCU_default_image_base_name "default")

# The output directory of the final image.
set(CANopenFestival_MCU_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/CANopenFestival_MCU")

# The full path to the final image.
set(CANopenFestival_MCU_default_full_path_to_image ${CANopenFestival_MCU_default_output_dir}/${CANopenFestival_MCU_default_image_name})
