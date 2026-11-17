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

#include <qsslsocket.h>
#include <qsslconfiguration.h>
#include <qsslcipher.h>
#include <qsslkey.h>

#include <ssl_test_data.h>

#include <cs_catch2.h>

TEST_CASE("QSslSocket traits", "[qsslsocket]")
{
#ifdef QT_SSL
   REQUIRE(std::is_copy_constructible_v<QSslSocket> == false);
   REQUIRE(std::is_move_constructible_v<QSslSocket> == false);

   REQUIRE(std::is_copy_assignable_v<QSslSocket> == false);
   REQUIRE(std::is_move_assignable_v<QSslSocket> == false);

   REQUIRE(std::is_nothrow_move_constructible_v<QSslSocket> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QSslSocket> == false);

   REQUIRE(std::has_virtual_destructor_v<QSslSocket> == true);
#endif
}

TEST_CASE("QSslSocket assign", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslSocket socket;
   const QSslConfiguration config_A = socket.sslConfiguration();

   // assign
   QSslConfiguration config_B;
   config_B = config_A;

   REQUIRE(config_B.isNull() == config_A.isNull());
   REQUIRE(config_B.protocol() == config_A.protocol());
#endif
}

TEST_CASE("QSslSocket certificate-a", "[qsslsocket]")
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
   QSslSocket socket;

   REQUIRE(socket.localCertificate().isNull() == true);
   REQUIRE(socket.privateKey().isNull() == true);

   //
   socket.setLocalCertificate(certificate);
   socket.setPrivateKey(key);

   REQUIRE(socket.localCertificate() == certificate);
   REQUIRE(socket.privateKey() == key);
#endif
}

TEST_CASE("QSslSocket certificate-b", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslCertificate certificate(SslTestData::certificatePem(), QSsl::Pem);
   REQUIRE(certificate.isNull() == false);

   //
   QSslSocket socket;

   socket.addCaCertificate(certificate);
   REQUIRE(socket.sslConfiguration().caCertificates().contains(certificate));

   //
   socket.addCaCertificates(QList<QSslCertificate>() << certificate);
   REQUIRE(socket.sslConfiguration().caCertificates().contains(certificate));
#endif
}

TEST_CASE("QSslSocket compression", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslSocket socket;
   QSslConfiguration config = socket.sslConfiguration();

   //
   config.setSslOption(QSsl::SslOptionDisableCompression, true);
   socket.setSslConfiguration(config);

   REQUIRE(socket.sslConfiguration().testSslOption(QSsl::SslOptionDisableCompression) == true);

   //
   config.setSslOption(QSsl::SslOptionDisableCompression, false);
   socket.setSslConfiguration(config);

   REQUIRE(socket.sslConfiguration().testSslOption(QSsl::SslOptionDisableCompression) == false);
#endif
}

TEST_CASE("QSslSocket configure", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslSocket socket;
   const QSslConfiguration config_A = socket.sslConfiguration();

   REQUIRE(config_A.isNull() == false);

   //
   socket.setSslConfiguration(config_A);

   REQUIRE(socket.sslConfiguration().isNull() == false);
#endif
}

TEST_CASE("QSslSocket constructor", "[qsslsocket]")
{
#ifdef QT_SSL
   bool ssl_Ok = QSslSocket::supportsSsl();

   if (! ssl_Ok) {
      printf("CopperSpice was built with SSL, it was not found at run time\n");
      return;
   }

   QSslSocket socket;

   REQUIRE(socket.isEncrypted() == false);
   REQUIRE(socket.isOpen() == false);
   REQUIRE(socket.mode() == QSslSocket::UnencryptedMode);
   REQUIRE(socket.peerCertificate().isNull() == true);
   REQUIRE(socket.peerCertificateChain().isEmpty() == true);
   REQUIRE(socket.sessionCipher().isNull() == true);
   REQUIRE(socket.sslErrors().isEmpty() == true);
   REQUIRE(socket.state()  == QAbstractSocket::UnconnectedState);

   //
   socket.abort();

   REQUIRE(socket.isEncrypted() == false);
   REQUIRE(socket.state() == QAbstractSocket::UnconnectedState);

#else
   printf("\nCopperSpice was NOT built with SSL support\n");

#endif
}

TEST_CASE("QSslSocket copy", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslSocket socket;
   const QSslConfiguration config_A = socket.sslConfiguration();

   // copy
   const QSslConfiguration config_C(config_A);

   REQUIRE(config_C.isNull() == config_A.isNull());
   REQUIRE(config_C.protocol() == config_A.protocol());
#endif
}

TEST_CASE("QSslSocket peer-verification", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslSocket socket;

   const QSslSocket::PeerVerifyMode mode = socket.peerVerifyMode();

   REQUIRE((mode == QSslSocket::AutoVerifyPeer || mode == QSslSocket::VerifyNone ||
         mode == QSslSocket::VerifyPeer || mode == QSslSocket::QueryPeer) == true);

   //
   socket.setPeerVerifyMode(QSslSocket::VerifyNone);

   REQUIRE(socket.peerVerifyMode() == QSslSocket::VerifyNone);

   //
   socket.setPeerVerifyMode(QSslSocket::VerifyPeer);

   REQUIRE(socket.peerVerifyMode() == QSslSocket::VerifyPeer);

   //
   socket.setPeerVerifyName("example.com");

   REQUIRE(socket.peerVerifyName() == QString("example.com"));
#endif
}

TEST_CASE("QSslSocket protocol", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslSocket socket;
   socket.setProtocol(QSsl::TlsV1_2);

   REQUIRE(socket.protocol() == QSsl::TlsV1_2);
#endif
}

TEST_CASE("QSslSocket setSslConfiguration-2", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslSocket socket;
   QSslConfiguration config = socket.sslConfiguration();

   config.setProtocol(QSsl::TlsV1_2);
   config.setPeerVerifyMode(QSslSocket::VerifyNone);
   config.setPeerVerifyDepth(2);

   socket.setSslConfiguration(config);

   //
   const QSslConfiguration actual = socket.sslConfiguration();

   REQUIRE(actual.protocol() == QSsl::TlsV1_2);
   REQUIRE(actual.peerVerifyMode() == QSslSocket::VerifyNone);
   REQUIRE(actual.peerVerifyDepth() == 2);
#endif
}

TEST_CASE("QSslSocket setSslConfiguration-3", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslSocket socket;
   QSslConfiguration config = socket.sslConfiguration();

   config.setProtocol(QSsl::TlsV1_3);
   config.setPeerVerifyMode(QSslSocket::VerifyNone);
   config.setPeerVerifyDepth(5);

   socket.setSslConfiguration(config);

   //
   const QSslConfiguration actual = socket.sslConfiguration();

   REQUIRE(actual.protocol() == QSsl::TlsV1_3);
   REQUIRE(actual.peerVerifyMode() == QSslSocket::VerifyNone);
   REQUIRE(actual.peerVerifyDepth() == 5);
#endif
}

TEST_CASE("QSslSocket version", "[qsslsocket]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   const QString version_A = QSslSocket::sslLibraryVersionString();

   REQUIRE(version_A.isEmpty() == false);

   //
   const long version_B = QSslSocket::sslLibraryVersionNumber();

   REQUIRE(version_B != 0);

   //
   const QString version_C = QSslSocket::sslLibraryBuildVersionString();

   REQUIRE(version_C.isEmpty() == false);

   //
   const long version_D = QSslSocket::sslLibraryBuildVersionNumber();

   REQUIRE(version_D != 0);

   //
   printf("Network SSL Run Time Version:  %s\n", csPrintable(version_A));
#endif
}
