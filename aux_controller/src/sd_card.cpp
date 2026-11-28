#include "sd_card.h"

#include <SPI.h>

#include "defs.h"
#include "logger.h"

static SPIClass vspi(VSPI);

File log_file;

void init_sd_card()
{
    SPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
    if (!SD.begin(PIN_SD_CS, vspi)) {
        log_serial("unable to init sd card");
        abort();
    }

    bool found = false;
    char name[64];
    // find the next available file
    for (size_t idx = 0; idx < SIZE_MAX; idx++) {
        snprintf(name, sizeof(name), "/log_%d.txt", idx);
        if (!SD.exists(name)) {
            found = true;
            break;
        }
    }

    if (!found) {
        log_serial("unable to create a file in sd card");
        abort();
    }

    log_file = SD.open(name, FILE_WRITE);
    if (!log_file) {
        log_serial("unable to open file");
        abort();
    }
}