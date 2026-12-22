set(incs
    .
    include
)

set(srcs
    ap_main.c
)

set(priv_req
    bk_common
    bk_event
    bk_wifi
    lwip_intf_v2_1
    bk_cli
    bk_vfs
    json
    easy_flash
    psa_mbedtls
    media_service
    multimedia
    unirtos
)

armino_component_register(
    SRCS "${srcs}"
    INCLUDE_DIRS "${incs}"
    PRIV_REQUIRES "${priv_req}"
)

if(CONFIG_PSA_MBEDTLS AND CONFIG_SW_CRYPTO)
    # This AP component is also packaged as ql_application in the customer SDK.
    armino_component_get_property(tls_lib psa_mbedtls COMPONENT_LIB)
    armino_component_get_property(tls_dir psa_mbedtls COMPONENT_DIR)
    target_compile_definitions(${tls_lib} PUBLIC
        MBEDTLS_USER_CONFIG_FILE="${CMAKE_CURRENT_LIST_DIR}/config/bk7258_ap/ql_mbedtls_extra_config.h"
    )

    # The SDK enables MBEDTLS_HKDF_C but omits its implementation from the target.
    target_sources(${tls_lib} PRIVATE "${tls_dir}/mbedtls/library/hkdf.c")
endif()
