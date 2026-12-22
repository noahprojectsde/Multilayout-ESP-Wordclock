#pragma once
// CA of the remote maintenance broker (mqtt.noahprojects.de). Public
// certificate, not a secret; its key never leaves the server. Copied from
// certs/ca.crt of the broker installation. Empty: remote maintenance stays off.

#include <pgmspace.h>

static const char REMOTE_CA_PEM[] PROGMEM =
    "-----BEGIN CERTIFICATE-----\n"
    "MIIDKzCCAhOgAwIBAgIUY6NMGFccwP1W+DOW4tfiAgRm2EYwDQYJKoZIhvcNAQEL\n"
    "BQAwHTEbMBkGA1UEAwwSV29yZENsb2NrIEZsZWV0IENBMB4XDTI2MTIyMjA5MTI0\n"
    "MVoXDTM2MTIxOTA5MTI0MVowHTEbMBkGA1UEAwwSV29yZENsb2NrIEZsZWV0IENB\n"
    "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEApBvUC60eIdXsiVfd9/la\n"
    "werZX+Ma9ADCrWrh0ZYBkWB0Yim97VBm7hF4W4Lw5EdJwyA8OAhrBRJbSyhcjCdt\n"
    "qicDFQzkHwvNHlyPjsOuTVs/1j1qZFtMGe4bXav/yX790+gVbXzewHCMwXspFjZW\n"
    "I90Hi1CP5tYOTp8E7ZUx9uovRduiJjWqqFVn6BW4xNV5wTZR9Hyl0oT2sDIahkLD\n"
    "LvIaR6GaOItKRaaIhMiphIYuygVrhcAf7yKFdnGFRMYGwvWJQ0eL8LyKyA3ujszz\n"
    "L6EWszb7zWJfT5jw45Kqu2/w2rBOvlyW/x4OecGiFkwdtdgF4HdH9cRUgiF8cF0h\n"
    "IQIDAQABo2MwYTAdBgNVHQ4EFgQU0P+B748wf2LmRNO8RnOhuHhxRcowHwYDVR0j\n"
    "BBgwFoAU0P+B748wf2LmRNO8RnOhuHhxRcowDwYDVR0TAQH/BAUwAwEB/zAOBgNV\n"
    "HQ8BAf8EBAMCAQYwDQYJKoZIhvcNAQELBQADggEBAHDorOSxT1NSo83+d2cyTIC+\n"
    "gEhsddIwNF8HbHwiqDPbwaOBmXruRHvOn3Atqg30ttmFG4O219e024T4bF2bDILk\n"
    "3bgfmmo90DdTi6DUrWWkVS81R1SDoFVLTEV/R1mqIfSzCJEsmT75XyL/FMy8cOTF\n"
    "YXi7CYzvYHuovbiXQV+Re3f0ykGGAYoEjsaIC4EOcZ43s5L/LgJPjOiiEoZgC3cN\n"
    "CfZGojNYg3mKa37bfgceihuN1vvoQnvTKQ6NJ5SwHd1BY0brL6yQER2r1lOktlwC\n"
    "De1+n4emNPQjcyCmJKS2eFG/v1tm2MpP6kjWnVrT8W5tIvcWk9ORrxcXsobI5uQ=\n"
    "-----END CERTIFICATE-----\n";
