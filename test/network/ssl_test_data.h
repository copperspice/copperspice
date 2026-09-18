/***********************************************************************
*
* Copyright (c) 2012-2026 Barbara Geller
* Copyright (c) 2012-2026 Ansel Sermersheim
*
* This file is part of CopperSpice.
*
* CopperSpice is free software. You can redistribute it and/or
* modify it under the terms of the GNU Lesser General Public License
* version 2.1 as published by the Free Software Foundation.
*
* CopperSpice is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
*
* https://www.gnu.org/licenses/
*
***********************************************************************/

// self-signed RSA certificate and private key

#ifndef CS_NETWORK_SSL_TEST_DATA_H
#define CS_NETWORK_SSL_TEST_DATA_H

#include <qbytearray.h>

namespace SslTestData {

inline QByteArray certificatePem()
{
   return QByteArray(
"-----BEGIN CERTIFICATE-----\n"
"MIIDzzCCAregAwIBAgIUcT+zhBq+5oBlX52Cpj/uSDELeBswDQYJKoZIhvcNAQEL\n"
"BQAwdzELMAkGA1UEBhMCVVMxEzARBgNVBAgMCkNhbGlmb3JuaWExETAPBgNVBAcM\n"
"CFNhbiBKb3NlMRkwFwYDVQQKDBBDb3BwZXJTcGljZSBUZXN0MQ8wDQYDVQQLDAZD\n"
"YXRjaDIxFDASBgNVBAMMC2NhdGNoMi50ZXN0MB4XDTI2MTEwOTAxMzQxNVoXDTM2\n"
"MTEwNjAxMzQxNVowdzELMAkGA1UEBhMCVVMxEzARBgNVBAgMCkNhbGlmb3JuaWEx\n"
"ETAPBgNVBAcMCFNhbiBKb3NlMRkwFwYDVQQKDBBDb3BwZXJTcGljZSBUZXN0MQ8w\n"
"DQYDVQQLDAZDYXRjaDIxFDASBgNVBAMMC2NhdGNoMi50ZXN0MIIBIjANBgkqhkiG\n"
"9w0BAQEFAAOCAQ8AMIIBCgKCAQEAp+4lXRngPWYE2nb8534iHsaf8BiEmBmPo66a\n"
"3TP6XPQMev5fqCYSqNdobnJzPBFpcOBIs9GtqjVfrwjlGWjruho9Zmqe6hmQGeRN\n"
"s/Gwr8y55F1CrkgjTWKeDoU2nQWSOl+KyteZetFhnBu/DJPBj5LaTcxKnKmmDItP\n"
"jdYbnJACRX7H/moUkyPQPjq8tniY8hTtniQzyEQL1s38TfDd3ERPEH8Q122aLGDg\n"
"of56PLXpVcPAhZz36QOs04rOdKs3HcyRT4E8fxATwJU5jBBmfpoKIvH6ud46FiRI\n"
"2ovwJgKtbZ0F+HtwZZHPq070a4AAM12mbHxeoVTlKhCeP6OVXwIDAQABo1MwUTAd\n"
"BgNVHQ4EFgQUn2hI+chdzr0WXOjK370Hts9n+dkwHwYDVR0jBBgwFoAUn2hI+chd\n"
"zr0WXOjK370Hts9n+dkwDwYDVR0TAQH/BAUwAwEB/zANBgkqhkiG9w0BAQsFAAOC\n"
"AQEAZ6ODWLVhvaGxwj2vL4C06KeD1GY4zqhKE+N2CpAclRTDrzZKWHw7giPMbnSW\n"
"LnSWT+uhiacGLmI8tZoLGXINvTbGkHGTW2Ms580s06X95I6vDNOR3TIVX+MM/Ud2\n"
"Wj/etA3MEx+xHk6KgEJawIsKnI9FFZv5sKc1bzVlHT+rppfTsI/Q1TgfwujE72xD\n"
"/s9jlqQ+RCpBTQYLBngUabRDvWcTatm3C+vhVBN7Sw8ztZZIHIrjOljeU0EtzDBI\n"
"zZcDJ7HRP+u6rjgDIwThlI/fzs0ixS9MOAIVZbG2dXoPgMms2Rn6e5dTUFRfMlq0\n"
"2NTi0H5awj5Ejh9zuXeLV11ADA==\n"
"-----END CERTIFICATE-----\n"
   );
}

inline QByteArray privateKeyPem()
{
   return QByteArray(
"-----BEGIN PRIVATE KEY-----\n"
"MIIEvgIBADANBgkqhkiG9w0BAQEFAASCBKgwggSkAgEAAoIBAQCn7iVdGeA9ZgTa\n"
"dvznfiIexp/wGISYGY+jrprdM/pc9Ax6/l+oJhKo12hucnM8EWlw4Eiz0a2qNV+v\n"
"COUZaOu6Gj1map7qGZAZ5E2z8bCvzLnkXUKuSCNNYp4OhTadBZI6X4rK15l60WGc\n"
"G78Mk8GPktpNzEqcqaYMi0+N1huckAJFfsf+ahSTI9A+Ory2eJjyFO2eJDPIRAvW\n"
"zfxN8N3cRE8QfxDXbZosYOCh/no8telVw8CFnPfpA6zTis50qzcdzJFPgTx/EBPA\n"
"lTmMEGZ+mgoi8fq53joWJEjai/AmAq1tnQX4e3Blkc+rTvRrgAAzXaZsfF6hVOUq\n"
"EJ4/o5VfAgMBAAECggEAGKi0LN0pW+q4qLnTPkz7xqglATUgd1M9j+wKSpQg3fhq\n"
"Qr9KnZ7lm4xyBdHhkP7/jDcrBdiy1y0aPVIhjh8likDjJkBe0IJrchnfvR4u80mt\n"
"PFbjfUMTiAAEtJ4kHF+ejtrLvyh0nZ/UZP+ACOFDiYknbEgk5qdUvj/QsUOw70bK\n"
"+pe8DFiDFqV4xhlOa7ppbLEVsURptJIYSh4TmvmCYJRoAok5bfw0i99XtihSRjT5\n"
"FGTcLWznw2i1s7PI0H8pXT11E64A3ScNdncs4pEomTxXQnPhdqfpf8a0Euiuade6\n"
"eVgFWmrA2M7ee1u0lxhhWFU/v2D/ClmCPOTehtAxTQKBgQDoopXFe1TTQVPursR4\n"
"sR8tIU8iYX/hQM+z3X6S9PVRi1b/BZDBnfcRtXwHng3TIGkxBiO9MlZ0x/jJ/f+i\n"
"WI834sPWxq0t74bilk91huxaSHA3QRjPADtt3Zcy2zcF8kzO2hC9zswYPAkREm2F\n"
"IpTuDHaa1qjBxSbaNH7Y4qlsAwKBgQC4y+XCu5HfMg+9gAfsBaV4jg5CdKYNXZNd\n"
"YbK/wugsPgThFtQwCrhza6hhUlxMOcEbf5pAeYNRftqFgUUyTOyA7ddVniyIT9PR\n"
"0x9G+Ro6MfZBvIJirtbJTZMCPiT7zFwRRui3jveuJm3ovcWfyOYqHUHH7yKD29Ut\n"
"kglwrBxodQKBgFFmsqmLYj8ZmNjn5m+k6pfME/ifzTNwjj0NwACEHmMOMr7Bn8lg\n"
"ENftfRzdPVEnAifZUiAdwQrT/kYPzqdr/ZE8k/JPSsHMEpKurdceAw4EUt/Cs3+b\n"
"QTBMXV+6PSKjiiTHQRxphBjmyPVkUVZIp3w0eDvt6NcEuXeY7tnNViMpAoGBAIup\n"
"9oU9c9rnIARNji8weUXqvxY0yQcS8PxDiW/qo8REPzXLJiUFBTCebgzXzVAC2lKp\n"
"FvChpcDjCc6ay6xffONYXkWkHO4Mvv82+82NGOhguEgoa7afg09y5KduRk9TvUWF\n"
"fP61+7VP8ANV4dWIZYPwxrWPo1tauvwNAjt4qKO9AoGBAL68iLqCBM+RGH4G3Ovo\n"
"6Kkaa0GQ6XSilnZhwwgwj+kP+OAL9EdDeuACDWAYzHsy7TG2I/KguFm6d5HIAwYd\n"
"rMKbCTNdSjQVsftExQ6tTMxzvVrL6OajFjO25oLbUZlZNkQTMbuau+d9kAL1TwI2\n"
"JOLlzC2GtdCqn/I7EnRam/ow\n"
"-----END PRIVATE KEY-----\n"
   );
}

}   // namespace SslTestData

#endif
