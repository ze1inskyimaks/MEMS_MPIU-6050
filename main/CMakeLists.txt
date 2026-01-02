idf_component_register( SRCS "MEMS_MPU-6050_esp-c3.c"
                        SRCS "MEMS/mems.c"
                        SRCS "tcp_client/tcp_client.c"
                        SRCS "wifi_protocol/wifi_protocol.c"

                    INCLUDE_DIRS "."
                    INCLUDE_DIRS "MEMS"
                    INCLUDE_DIRS "tcp_client"
                    INCLUDE_DIRS "wifi_protocol"
)
