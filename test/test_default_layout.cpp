/*
 * The default front: 11 x 11 letters, no separate minute LEDs.
 *
 * The strip runs in a serpentine that starts bottom left (121 LEDs). The
 * firmware reaches that order with Ger11x11V3, MEANDER_ROWS and
 * MIRROR_FRONT_HORIZONTAL: the mirror flips the rows of the front buffer
 * before getFrontMatrixIndex().
 */

#include "WordClockState.h"

#include "WordClockTypes/ClockType.hpp"

GLOBAL G = {};
uint32_t frontMatrix[MAX_ROW_SIZE] = {0};
uint8_t frontWordId[MAX_ROW_SIZE][MAX_COL_SIZE] = {{WORD_ID_NONE}};

#include "AllLayouts.gen.h"

#include "support/check.h"

namespace {

// Expected strip index, row 0 = top row, col 0 = left column. The bottom row
// runs left to right, the row above right to left, and so on.
uint16_t expectedLed(uint8_t row, uint8_t col) {
    const uint8_t rows = 11;
    const uint8_t cols = 11;
    const uint8_t fromBottom = rows - 1 - row;
    return fromBottom * cols + (fromBottom % 2 == 0 ? col : cols - 1 - col);
}

} // namespace

int main() {
    G.buildTypeDef = BuildTypeDef::Normal;
    G.layoutVariant[MeanderRows] = true;
    G.layoutVariant[MirrorHorizontal] = true;

    ClockType *layout = &_de11x11V3;
    check(layout->rowsWordMatrix() == 11, "11 rows");
    check(layout->colsWordMatrix() == 11, "11 columns");

    char message[96];
    for (uint8_t row = 0; row < 11; row++) {
        for (uint8_t col = 0; col < 11; col++) {
            const uint16_t firmware =
                layout->getFrontMatrixIndex(mirroredRow(row, 11), col);
            snprintf(message, sizeof(message),
                     "letter row %u col %u: firmware %u, expected %u", row, col,
                     firmware, expectedLed(row, col));
            check(firmware == expectedLed(row, col), message);
        }
    }

    check(!layout->hasMinuteLeds(), "no separate minute LEDs");
    check(!layout->supportsMinuteVariant(MinuteVariant::InWords),
          "bottom row holds letters only, no minute dots");
    check(layout->supportedMinuteVariantMask() == 1, "minute display off only");
    check(layout->numPixelsOnStrip() == 121, "121 LEDs on the strip");
    check(!layout->prefersDreiviertel(), "9:45 reads viertel vor");

    return report("default layout");
}
