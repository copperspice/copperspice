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

#include <qsslconfiguration.h>
#include <qsslcipher.h>
#include <qsslkey.h>

#include <ssl_test_data.h>

#include <cs_catch2.h>

TEST_CASE("QSslConfiguration traits", "[qsslconfiguration]")
{
#ifdef QT_SSL
   REQUIRE(std::is_copy_constructible_v<QSslConfiguration> == true);
   REQUIRE(std::is_move_constructible_v<QSslConfiguration> == true);

   REQUIRE(std::is_copy_assignable_v<QSslConfiguration> == true);
   REQUIRE(std::is_move_assignable_v<QSslConfiguration> == true);

   REQUIRE(std::is_nothrow_move_constructible_v<QSslConfiguration> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QSslConfiguration> == false);

   REQUIRE(std::has_virtual_destructor_v<QSslConfiguration> == false);
#endif
}

TEST_CASE("QSslConfiguration assign", "[qsslconfiguration]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslConfiguration config_A;

   config_A.setProtocol(QSsl::TlsV1_2);
   config_A.setPeerVerifyDepth(4);

   QSslConfiguration config_B;
   config_B = config_A;

   REQUIRE(config_B == config_A);
   REQUIRE(config_B != QSslConfiguration());

   //
   config_B.setPeerVerifyDepth(5);

   REQUIRE(config_B != config_A);
#endif
}

TEST_CASE("QSslConfiguration certificate-test", "[qsslconfiguration]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslCertificate certificate(SslTestData::certificatePem(), QSsl::Pem);
   const QSslKey key(SslTestData::privateKeyPem(), QSsl::Rsa, QSsl::Pem, QSsl::PrivateKey);

   REQUIRE(certificate.isNull() == false);
   REQUIRE(key.isNull() == false);

   //
   QSslConfiguration config;
   config.setLocalCertificate(certificate);
   config.setLocalCertificateChain(QList<QSslCertificate>() << certificate);
   config.setPrivateKey(key);
   config.setCaCertificates(QList<QSslCertificate>() << certificate);

   REQUIRE(config.localCertificate() == certificate);
   REQUIRE(config.localCertificateChain().size() == 1);
   REQUIRE(config.localCertificateChain().first() == certificate);
   REQUIRE(config.privateKey() == key);
   REQUIRE(config.caCertificates().size() == 1);
   REQUIRE(config.caCertificates().first() == certificate);
#endif
}

TEST_CASE("QSslConfiguration configure", "[qsslconfiguration]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslConfiguration config_A;

   REQUIRE(config_A.isNull() == true);
   REQUIRE(config_A.protocol() == QSsl::SecureProtocols);
   REQUIRE(config_A.peerVerifyDepth() == 0);

   //
   const QSslConfiguration config_B = QSslConfiguration::defaultConfiguration();

   REQUIRE(config_B.isNull() == false);
   REQUIRE(config_B.protocol() != QSsl::UnknownProtocol);
   REQUIRE(config_B.peerVerifyDepth() == 0);
#endif
}

TEST_CASE("QSslConfiguration copy", "[qsslconfiguration]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslConfiguration config_A;

   config_A.setProtocol(QSsl::TlsV1_2);
   config_A.setPeerVerifyDepth(4);

   QSslConfiguration config_B(config_A);

   REQUIRE(config_B == config_A);
   REQUIRE(config_B != QSslConfiguration());

   //
   config_B.setPeerVerifyDepth(5);

   REQUIRE(config_B != config_A);
#endif
}

TEST_CASE("QSslConfiguration next-protocol", "[qsslconfiguration]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QList<QSslCipher> supportedCiphers = QSslConfiguration::supportedCiphers();

   REQUIRE(supportedCiphers.isEmpty() == false);

   //
   const QList<QSslCipher> cipherFirst = QList<QSslCipher>() << supportedCiphers.first();

   QSslConfiguration config;
   config.setCiphers(cipherFirst);

   REQUIRE(config.ciphers() == cipherFirst);

   //
   const QList<QByteArray> protocols = QList<QByteArray>() << QByteArray("http/1.1") << QByteArray("h2");
   config.setAllowedNextProtocols(protocols);

   REQUIRE(config.allowedNextProtocols() == protocols);
   REQUIRE(config.nextNegotiatedProtocol().isEmpty() == true);
   REQUIRE(config.nextProtocolNegotiationStatus() == QSslConfiguration::NextProtocolNegotiationNone);
#endif
}

TEST_CASE("QSslConfiguration swap", "[qsslconfiguration]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslConfiguration config_A;
   config_A.setProtocol(QSsl::TlsV1_2);

   QSslConfiguration config_B;
   config_B.setProtocol(QSsl::TlsV1_3);

   REQUIRE(config_B != config_A);

   //
   config_A.swap(config_B);

   REQUIRE(config_A.protocol() == QSsl::TlsV1_3);
   REQUIRE(config_B.protocol() == QSsl::TlsV1_2);
#endif
}
