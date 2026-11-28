#ifndef DSX_CRC32_H
#define DSX_CRC32_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Computes IEEE 802.3 32-bit CRC (Little-Endian)
 * Used by DualSense for Bluetooth output & feature reports.
 */
uint32_t dsx_crc32_le(uint32_t seed, const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* DSX_CRC32_H */
