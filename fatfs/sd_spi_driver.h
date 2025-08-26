#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "ffconf.h"
#include "diskio.h"
#include "ff.h"

DSTATUS sd_spi_driver_init(BYTE pdrv);
DSTATUS sd_spi_driver_status(BYTE pdrv);
DRESULT sd_spi_driver_read(BYTE pdrv, BYTE *buff, DWORD sector, UINT count);
#if FF_FS_READONLY == 0
DRESULT sd_spi_driver_write(BYTE pdrv, const BYTE *buff, DWORD sector, UINT count);
#endif
DRESULT sd_spi_driver_ioctl(BYTE pdrv, BYTE cmd, void *buff);

#ifdef __cplusplus
}
#endif
