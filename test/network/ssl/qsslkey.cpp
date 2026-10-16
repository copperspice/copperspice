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

#include <qsslkey.h>
#include <qsslsocket.h>

#include <ssl_test_data.h>

#include <cs_catch2.h>

TEST_CASE("QSslKey traits", "[qsslkey]")
{
#ifdef QT_SSL
   REQUIRE(std::is_copy_constructible_v<QSslKey> == true);
   REQUIRE(std::is_move_constructible_v<QSslKey> == true);

   REQUIRE(std::is_copy_assignable_v<QSslKey> == true);
   REQUIRE(std::is_move_assignable_v<QSslKey> == true);

   REQUIRE(std::is_nothrow_move_constructible_v<QSslKey> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QSslKey> == false);

   REQUIRE(std::has_virtual_destructor_v<QSslKey> == false);
#endif
}

TEST_CASE("QSslKey assign", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslKey key_A;
   QSslKey key_B;

   key_B = key_A;

   REQUIRE(key_A.isNull() == true);
   REQUIRE(key_B.isNull() == true);

   REQUIRE(key_A == key_B);
#endif
}

TEST_CASE("QSslKey certificate-public-key", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslCertificate certificate(SslTestData::certificatePem(), QSsl::Pem);

   REQUIRE(certificate.isNull() == false);

   //
   const QSslKey publicKey = certificate.publicKey();

   REQUIRE(publicKey.isNull() == false);

   REQUIRE(publicKey.algorithm()       == QSsl::Rsa);
   REQUIRE(publicKey.length()          == 2048);
   REQUIRE(publicKey.toDer().isEmpty() == false);
   REQUIRE(publicKey.toPem().isEmpty() == false);
   REQUIRE(publicKey.type()            == QSsl::PublicKey);

   //
   const QSslKey roundTrip(publicKey.toDer(), QSsl::Rsa, QSsl::Der, QSsl::PublicKey);

   REQUIRE(roundTrip.isNull() == false);
   REQUIRE(roundTrip == publicKey);
#endif
}

TEST_CASE("QSslKey constructor", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslKey key;

   REQUIRE(key.isNull() == true);
   REQUIRE(key.length() == -1);

   //
   key.clear();

   REQUIRE(key.isNull() == true);
#endif
}

TEST_CASE("QSslKey copy", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   const QSslKey key_A(SslTestData::privateKeyPem(), QSsl::Rsa, QSsl::Pem, QSsl::PrivateKey);
   QSslKey key_B(key_A);

   REQUIRE(key_A.isNull() == false);
   REQUIRE(key_B.isNull() == false);

   REQUIRE(key_A == key_B);
   REQUIRE(key_A.handle() == key_B.handle());
#endif
}

TEST_CASE("QSslKey equality", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslKey key_A;
   QSslKey key_B;

   REQUIRE(key_A == key_B);
#endif
}

TEST_CASE("QSslKey invalid-data", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   //
   const QByteArray data_A("INVALID PRIVATE KEY DATA");
   QSslKey key_A(data_A, QSsl::Rsa, QSsl::Pem);

   REQUIRE(key_A.isNull() == true);

   //
   const QByteArray data_B("INVALID DER DATA");
   QSslKey key_B(data_B, QSsl::Rsa, QSsl::Pem);

   REQUIRE(key_B.isNull() == true);
#endif
}

TEST_CASE("QSslKey swap", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   QSslKey key_A(SslTestData::privateKeyPem(), QSsl::Rsa, QSsl::Pem, QSsl::PrivateKey);
   QSslKey key_B;

   key_B.swap(key_A);

   REQUIRE(key_A.isNull() == true);
   REQUIRE(key_B.isNull() == false);

   //
   key_B.clear();

   REQUIRE(key_B.isNull() == true);
   REQUIRE(key_B.length() == -1);
#endif
}

TEST_CASE("QSslKey valid-RSA", "[qsslkey]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslKey key(SslTestData::privateKeyPem(), QSsl::Rsa, QSsl::Pem, QSsl::PrivateKey);

   REQUIRE(key.isNull() == false);

   REQUIRE(key.algorithm()       == QSsl::Rsa);
   REQUIRE(key.length()          == 2048);
   REQUIRE(key.toDer().isEmpty() == false);
   REQUIRE(key.toPem().isEmpty() == false);
   REQUIRE(key.type()            == QSsl::PrivateKey);

   //
   const QByteArray der = key.toDer();
   REQUIRE(der.isEmpty() == false);

   const QSslKey fromDer(key.toDer(), QSsl::Rsa, QSsl::Der, QSsl::PrivateKey);
   REQUIRE(fromDer.isNull() == false);
   REQUIRE(fromDer.length() == 2048);
   REQUIRE(fromDer == key);
#endif
}
