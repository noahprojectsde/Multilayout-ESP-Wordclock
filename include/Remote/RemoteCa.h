#pragma once
// CA of the remote maintenance broker (mqtt.noahprojects.de). Public
// certificate, not a secret; its key never leaves the server. Copied from
// certs/ca.crt of the broker installation. Empty: remote maintenance stays off.

#include <pgmspace.h>

static const char REMOTE_CA_PEM[] PROGMEM = "";
