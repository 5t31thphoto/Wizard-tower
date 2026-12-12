// Unpacks the sprite pixels once at boot. They ship deflated in flash (or, built with
// WK_SPRITES_ON_SD, as /wizkeep/sprites.z on the SD card) and live unpacked in PSRAM.
#include "core.h"
#include "inflate.h"

const uint8_t *SPRITE_PX = nullptr;

const char *assetsInit() {
  uint8_t *px = (uint8_t *)plat::bigAlloc(SPRITE_PX_SIZE);
  if (!px) return "Not enough memory for the pictures.";
#ifdef WK_SPRITES_ON_SD
  uint8_t *z = (uint8_t *)plat::bigAlloc(SPRITE_PX_Z_SIZE);
  if (!z) return "Not enough memory for the pictures.";
  long n = plat::readFile("/wizkeep/sprites.z", z, SPRITE_PX_Z_SIZE);
  if (n != SPRITE_PX_Z_SIZE) return "No picture file on the SD card. Download sprites.z from the install page and put it in a folder called wizkeep on the card.";
  size_t got = inflateRaw(z, SPRITE_PX_Z_SIZE, px, SPRITE_PX_SIZE);
  plat::bigFree(z);
#else
  size_t got = inflateRaw(SPRITE_PX_Z, SPRITE_PX_Z_SIZE, px, SPRITE_PX_SIZE);
#endif
  if (got != SPRITE_PX_SIZE) return "The picture file on the SD card doesn't match this firmware. Download sprites.z again.";
  SPRITE_PX = px;
  return nullptr;
}
