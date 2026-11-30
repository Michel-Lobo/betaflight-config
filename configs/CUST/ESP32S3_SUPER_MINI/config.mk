# ESP32-S3 Super Mini uses the ESP32-S3FH4R2 (4 MB in-package flash, 2 MB
# quad PSRAM). Build for 4 MB; the partition table ends at 0x220000, so it
# fits. Included before target.mk / ESP32S3.mk, which set MCU_FLASH_SIZE with
# ?=, so this value wins.
MCU_FLASH_SIZE := 4096
