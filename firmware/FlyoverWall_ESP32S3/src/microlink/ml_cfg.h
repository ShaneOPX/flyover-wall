/* Build settings for the Arduino build. These replace the ESP-IDF menuconfig
 * (Kconfig) values that MicroLink normally reads from sdkconfig.h.
 * A Kconfig "bool n" is simply left undefined here. */
#pragma once
#define CONFIG_ML_MAX_PEERS            8
#define CONFIG_ML_NVS_MAX_PEERS        16
#define CONFIG_ML_FILTER_MAX_ENTRIES   256
#define CONFIG_ML_DERP_VERIFY_CERT     1
#define CONFIG_ML_DERP_REGION          9      /* Dallas */
#define CONFIG_ML_PRIORITY_PEER_IP     ""
#define CONFIG_ML_H2_BUFFER_SIZE_KB    64     /* small tailnets; the library default is 512 (needs PSRAM) */
#define CONFIG_ML_JSON_BUFFER_SIZE_KB  64
#define CONFIG_ML_ADVERTISE_ROUTES     ""
#define CONFIG_ML_UDP_RX_TASK_PRIO     5
#define CONFIG_ML_STOP_TIMEOUT_MS      30000
#define CONFIG_ML_LOG_LEVEL            3
#define CONFIG_ML_DEVICE_NAME          ""
#define CONFIG_ML_CTRL_HOST            "controlplane.tailscale.com"
#define CONFIG_ML_CTRL_TLS_VERIFY_CERT 1
#define CONFIG_ML_CTRL_NOISE_PUBKEY_HEX_DEFAULT ""
