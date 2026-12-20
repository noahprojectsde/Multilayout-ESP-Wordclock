/*
 * Remote maintenance speaks to a server that only checks what the clock sends:
 * a malformed id or payload is not rejected by the clock, it silently lands in
 * the wrong setting. These pure helpers carry that contract.
 */

#include "WordClockState.h"

#include "Remote/RemoteLogic.h"
#include "support/check.h"

#include <string.h>

GLOBAL G;

static uint32_t counter = 0;
static uint32_t countingRng() { return counter++ * 2654435761u; }

static bool eq(const char *a, const char *b) { return strcmp(a, b) == 0; }

static void cmdPrefix(char (&out)[4], uint8_t command) {
    snprintf(out, sizeof(out), "%03u", command);
}

int main() {
    char id[12];
    remote::deviceId(0x00abc123, id);
    check(eq(id, "wc-abc123"), "deviceId pads lowercase hex");
    remote::deviceId(0x1, id);
    check(eq(id, "wc-000001"), "deviceId zero-pads to six digits");

    char pw[33];
    remote::makePassword(countingRng, pw);
    check(strlen(pw) == 32, "password has 32 characters");
    check(strspn(pw, "0123456789abcdef") == 32, "password is lowercase hex");
    check(remote::passwordValid(pw, sizeof(pw)), "generated password valid");
    check(!remote::passwordValid("abc", 4), "short password invalid");
    char bad[33];
    memset(bad, 'G', 32);
    bad[32] = 0;
    check(!remote::passwordValid(bad, sizeof(bad)), "non-hex password invalid");
    char unterminated[33];
    memset(unterminated, 'a', sizeof(unterminated));
    check(!remote::passwordValid(unterminated, sizeof(unterminated)),
          "unterminated password invalid");

    HsbColor c;
    check(remote::hexToHsb("#ffffff", c) && c.B == 1.f && c.S == 0.f,
          "white parses");
    check(remote::hexToHsb("#ff0000", c) && c.H == 0.f && c.S == 1.f,
          "red parses");
    check(!remote::hexToHsb("ff0000", c), "missing hash rejected");
    check(!remote::hexToHsb("#ff00", c), "short hex rejected");
    check(!remote::hexToHsb("#gg0000", c), "non-hex rejected");
    check(!remote::hexToHsb("#ff00000", c), "long hex rejected");
    char hex[8];
    remote::hexToHsb("#ff8000", c);
    remote::hsbToHex(c, hex);
    check(eq(hex, "#ff8000"), "hex round trip");
    remote::hexToHsb("#123456", c);
    remote::hsbToHex(c, hex);
    check(eq(hex, "#123456"), "hex round trip dark colour");

    char p[4];
    char expected[40];

    const uint8_t h[8] = {10, 20, 30, 40, 50, 60, 70, 80};
    char bri[34];
    cmdPrefix(p, COMMAND_SET_BRIGHTNESS);
    snprintf(expected, sizeof(expected), "%s010020030040050060070080055001", p);
    check(remote::brightnessPayload(h, 55, bri) == 33 && eq(bri, expected),
          "brightness payload keeps effect brightness and saves");

    char col[22];
    cmdPrefix(p, COMMAND_MODE_WORD_CLOCK);
    snprintf(expected, sizeof(expected), "%s000180100100050005", p);
    check(remote::colorPayload(COMMAND_MODE_WORD_CLOCK, HsbColor(0.5f, 1, 1),
                               50, 5, col) == 21 &&
              eq(col, expected),
          "colour payload");

    char ap[10];
    cmdPrefix(p, COMMAND_SET_ACCESS_POINT);
    snprintf(expected, sizeof(expected), "%s002000", p);
    check(remote::accessPointPayload(2, ap) == 9 && eq(ap, expected),
          "access point payload keeps password");

    check(remote::apModeFromName("off") == 0, "ap off");
    check(remote::apModeFromName("afterboot") == 2, "ap afterboot");
    check(remote::apModeFromName("x") == -1, "ap unknown");
    check(eq(remote::apModeName(3), "nowifi"), "ap name");

    check(remote::parseCmd("wink") == remote::Cmd::Wink, "cmd wink");
    check(remote::parseCmd("reboot") == remote::Cmd::Reboot, "cmd reboot");
    check(remote::parseCmd("set") == remote::Cmd::Set, "cmd set");
    check(remote::parseCmd("ota") == remote::Cmd::Ota, "cmd ota");
    check(remote::parseCmd("") == remote::Cmd::Unknown, "cmd empty");
    check(remote::parseCmd(nullptr) == remote::Cmd::Unknown, "cmd null");

    check(remote::backoffMs(0) == 15000, "backoff start");
    check(remote::backoffMs(2) == 60000, "backoff doubles");
    check(remote::backoffMs(10) == 600000, "backoff capped");
    check(remote::backoffMs(255) == 600000, "backoff no overflow");

    return report("remote logic");
}
