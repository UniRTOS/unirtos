if(CONFIG_QOSA_BK7258_PLATFORM_FUNC)
    set(target qthing)
    add_components_libraries($<TARGET_FILE:${target}>)
    add_library(${target} STATIC)
    set_target_properties(${target} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY ${out_unir_lib_dir})
    target_include_directories(${target} PRIVATE ${SOURCE_TOP_DIR})
    target_include_directories(${target} PRIVATE ${SOURCE_SYS_DEBUG_DIR})
    target_include_directories(${target} PRIVATE ${SOURCE_SYS_OS_DIR})
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/port/inc)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/platform)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/platform/hal_os)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/platform/hal_driver)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/kernel)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/cloud)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/cloud/modbus)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/cloud/link)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/cloud/gateway)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/cloud/feature)
    target_include_directories(${target} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/cloud/common)
    target_include_directories(${target} PRIVATE ${UNIRTOS_COMPONENTS_DIR}/include)
    target_include_directories(${target} PRIVATE ${arch_prj_dir}/ql_components/unirtos/generated)

    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/components/cmsis/CMSIS_5/CMSIS/Core/Include")

    target_include_directories(${target} PUBLIC "${BK7258_AP_ROOT}/middleware/driver")
    target_include_directories(${target} PUBLIC "${BK7258_AP_ROOT}/middleware/driver/flash")
    target_include_directories(${target} PUBLIC "${BK7258_AP_ROOT}/middleware/driver/bk7258_ap")
    target_include_directories(${target} PUBLIC "${BK7258_AP_ROOT}/middleware/driver/reset_reason")
    target_include_directories(${target} PUBLIC "${BK7258_AP_ROOT}/components/easy_flash/easy_flash_V4.X/inc")
    target_include_directories(${target} PUBLIC "${BK7258_AP_ROOT}/middleware/boards/bk7258_ap/partitions")
    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/middleware/driver/uart")
    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/components/bk_cli")
    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/components/bk_cli/include/bk_private")
    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/components/bk_wifi/include")
    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/components/bk_wifi/include/bk_private")
    target_include_directories(${target} PRIVATE "${BK7258_AP_ROOT}/middleware/driver/include/bk_private")

    target_compile_definitions(${target} PRIVATE
        OC=\"FCM665D\"
        ATI=\"FCM665DAAR01A01\"
        V=\"V01\"
        CONFIG_PLATFORM_BRANCH_BK7258DM=1
    )

    target_add_sources(${target} PRIVATE
        FCM665D/port/src/ql_ble.c
        FCM665D/port/src/ql_crc.c
        FCM665D/port/src/ql_flash.c
        FCM665D/port/src/ql_gpio.c
        FCM665D/port/src/ql_mem.c
        FCM665D/port/src/ql_os.c
        FCM665D/port/src/ql_sha256.c
        FCM665D/port/src/ql_sys.c
        FCM665D/port/src/ql_timer.c
        FCM665D/port/src/ql_uart.c
        FCM665D/port/src/ql_wdg.c
        FCM665D/port/src/ql_wlan.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_prdtest.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_thread.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_system.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_socket.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_semaphore.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_ota.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_mutex.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_memory.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_log.c
        FCM665D/sdk/fcm665d/platform/hal_os/qhal_file.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_gpio.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_timer.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_flash.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_ble_base.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_ble_client.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_ble_server.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_watchdog.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_wifi_ap.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_wifi_base.c
        FCM665D/sdk/fcm665d/platform/hal_driver/qhal_wifi_station.c
    )
        
    add_components_libraries(${CMAKE_CURRENT_SOURCE_DIR}/FCM665D/sdk/fcm665d/libs/libqthsdk.a)

    target_link_libraries_if(CONFIG_QOSA_LINK_SYSTEM_LIBRARIES_FUNC THEN ${target} system_os)
endif()
