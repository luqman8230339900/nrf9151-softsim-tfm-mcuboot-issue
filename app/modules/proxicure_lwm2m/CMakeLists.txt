# SPDX-License-Identifier: Apache-2.0

# CRITICAL: Don't build this library for MCUboot or TFM
if(CONFIG_MCUBOOT OR CONFIG_TFM_BUILD)
    return()
endif()

add_subdirectory(events)
add_subdirectory(fota_external)
add_subdirectory(ipso)
add_subdirectory(lwm2m)
add_subdirectory(modules)
add_subdirectory(sensors)
add_subdirectory(ui)