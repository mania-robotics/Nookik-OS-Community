# Build dependency inventory

Arduino ESP32 3.3.12 / ESP32-S3. Header evidence is a scan, not a license grant. Counts include unused source files within each library. Unclassified files require upstream review before redistribution.

| Arduino input | Version | Local evidence |
|---|---|---|
| esp32 | 3.3.12 | LGPL notice (40), unclassified (80), Apache-2.0 (10), MIT notice (1) |
| esp32s3 | 3.3.12 | unclassified (1) |
| GFX_Library_for_Arduino | 1.6.4 | unclassified (208) |
| SPI | 3.3.12 | LGPL notice (2) |
| Wire | 3.3.12 | LGPL notice (2) |
| ESP_I2S | 3.3.12 | unclassified (3) |
| Preferences | 3.3.12 | unclassified (2) |
| WiFi | 3.3.12 | LGPL notice (13), unclassified (3), Apache-2.0 (2) |
| Network | 3.3.12 | LGPL notice (5), Apache-2.0 (7), MIT notice (1) |
| ArduinoOTA | 3.3.12 | unclassified (2) |
| Update | 3.3.12 | Apache-2.0 (6), unclassified (2) |
| ESPmDNS | 3.3.12 | MIT notice (2) |
| Hash | 3.3.12 | unclassified (8) |

## Linker archive references

ESP-IDF v5.5.5 b774170ff46. Map references can include discarded sections. External toolchain archives are not shipped. Unknown and binary-only entries are not cleared for redistribution.

| Archive | Component version or source | Header evidence |
|---|---|---|
| core.a | toolchain/core | no local source headers |
| libapp_update.a | IDF bundle | Apache-2.0 (1) |
| libbootloader_support.a | IDF bundle | Apache-2.0 (20) |
| libbt.a | IDF bundle | Apache-2.0 (190), unclassified (78), Unlicense OR CC0-1.0 (8), BSD notice (1) |
| libbtbb.a | toolchain/core | no local source headers |
| libbtdm_app.a | toolchain/core | no local source headers |
| libc.a | toolchain/core | no local source headers |
| libchmorgan__esp-libhelix-mp3.a | 1.0.3 | unclassified (4) |
| libcoexist.a | toolchain/core | no local source headers |
| libcore.a | toolchain/core | no local source headers |
| libcxx.a | toolchain/core | no local source headers |
| libefuse.a | IDF bundle | Apache-2.0 (4) |
| libesp-tls.a | IDF bundle | Apache-2.0 (8) |
| libesp_app_format.a | IDF bundle | Apache-2.0 (1) |
| libesp_coex.a | IDF bundle | Apache-2.0 (6) |
| libesp_common.a | IDF bundle | Apache-2.0 (10) |
| libesp_driver_gpio.a | IDF bundle | Apache-2.0 (8) |
| libesp_driver_i2c.a | IDF bundle | Apache-2.0 (4) |
| libesp_driver_i2s.a | IDF bundle | Apache-2.0 (13) |
| libesp_driver_rmt.a | IDF bundle | Apache-2.0 (6) |
| libesp_driver_spi.a | IDF bundle | Apache-2.0 (8) |
| libesp_driver_tsens.a | IDF bundle | Apache-2.0 (2) |
| libesp_driver_uart.a | IDF bundle | Apache-2.0 (7) |
| libesp_driver_usb_serial_jtag.a | IDF bundle | Apache-2.0 (4) |
| libesp_eth.a | IDF bundle | Apache-2.0 (14) |
| libesp_event.a | IDF bundle | Apache-2.0 (3) |
| libesp_http_client.a | IDF bundle | Apache-2.0 (1) |
| libesp_http_server.a | IDF bundle | Apache-2.0 (1) |
| libesp_https_ota.a | IDF bundle | Apache-2.0 (1) |
| libesp_https_server.a | IDF bundle | Apache-2.0 (1) |
| libesp_hw_support.a | IDF bundle | Apache-2.0 (111) |
| libesp_lcd.a | IDF bundle | Apache-2.0 (16) |
| libesp_mm.a | IDF bundle | Apache-2.0 (6) |
| libesp_netif.a | IDF bundle | Apache-2.0 (11) |
| libesp_partition.a | IDF bundle | Apache-2.0 (2) |
| libesp_phy.a | IDF bundle | Apache-2.0 (7) |
| libesp_pm.a | IDF bundle | Apache-2.0 (10) |
| libesp_psram.a | IDF bundle | Apache-2.0 (7) |
| libesp_ringbuf.a | IDF bundle | Apache-2.0 (1) |
| libesp_rom.a | IDF bundle | Apache-2.0 (40), unclassified (3), BSD-3-Clause (5) |
| libesp_security.a | IDF bundle | Apache-2.0 (2) |
| libesp_system.a | IDF bundle | Apache-2.0 (32) |
| libesp_timer.a | IDF bundle | Apache-2.0 (2) |
| libesp_vfs_console.a | IDF bundle | Apache-2.0 (3) |
| libesp_wifi.a | IDF bundle | Apache-2.0 (24) |
| libespcoredump.a | IDF bundle | Apache-2.0 (3) |
| libespnow.a | toolchain/core | no local source headers |
| libespressif__cjson.a | 1.7.19~2 | MIT notice (3), unclassified (20) |
| libespressif__esp_diagnostics.a | 1.3.4 | Apache-2.0 (5) |
| libespressif__mdns.a | 1.13.1 | Apache-2.0 (2) |
| libespressif__network_provisioning.a | 1.0.2 | Apache-2.0 (6) |
| libfreertos.a | IDF bundle | Apache-2.0 (6), MIT (20) |
| libgcc.a | toolchain/core | no local source headers |
| libhal.a | IDF bundle | Apache-2.0 (214), unclassified (1) |
| libheap.a | IDF bundle | Apache-2.0 (7), BSD-3-Clause (3) |
| libhttp_parser.a | IDF bundle | MIT notice (1) |
| liblog.a | IDF bundle | Apache-2.0 (20) |
| liblwip.a | IDF bundle | BSD notice (155), unclassified (11), Apache-2.0 (17), BSD-3-Clause (6) |
| libm.a | toolchain/core | no local source headers |
| libmbedcrypto.a | toolchain/core | no local source headers |
| libmbedtls.a | IDF bundle | Apache-2.0 (38), Apache-2.0 OR GPL-2.0-or-later (163), unclassified (15) |
| libmbedtls_2.a | toolchain/core | no local source headers |
| libmbedx509.a | toolchain/core | no local source headers |
| libmesh.a | toolchain/core | no local source headers |
| libnet80211.a | toolchain/core | no local source headers |
| libnewlib.a | IDF bundle | Apache-2.0 (26), BSD-2-Clause-FreeBSD AND Apache-2.0 (1) |
| libnvs_flash.a | IDF bundle | Apache-2.0 (3), unclassified (1) |
| libnvs_sec_provider.a | IDF bundle | Apache-2.0 (2) |
| libphy.a | toolchain/core | no local source headers |
| libpp.a | toolchain/core | no local source headers |
| libprotobuf-c.a | IDF bundle | BSD notice (14), unclassified (1) |
| libprotocomm.a | IDF bundle | Apache-2.0 (7), unclassified (7) |
| libpthread.a | IDF bundle | Apache-2.0 (1) |
| libsmartconfig.a | toolchain/core | no local source headers |
| libsoc.a | IDF bundle | Apache-2.0 (166), unclassified (8) |
| libspi_flash.a | IDF bundle | Apache-2.0 (19), unclassified (1) |
| libstdc++.a | toolchain/core | no local source headers |
| libtcp_transport.a | IDF bundle | Apache-2.0 (4), unclassified (1) |
| libvfs.a | IDF bundle | Apache-2.0 (8), unclassified (1) |
| libwpa_supplicant.a | IDF bundle | GPL notice (3), unclassified (1), Apache-2.0 (10) |
| libxt_hal.a | toolchain/core | no local source headers |
| libxtensa.a | IDF bundle | Apache-2.0 (12), unclassified (5), MIT (4), MIT notice (26) |

Production-only map references excluded from this build: libespressif__qrcode.a
