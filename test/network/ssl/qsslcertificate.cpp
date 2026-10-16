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

#include <qsslcertificate.h>
#include <qsslkey.h>
#include <qsslsocket.h>

#include <qbuffer.h>
#include <qcryptographichash.h>
#include <qstringlist.h>

#include <ssl_test_data.h>

#include <cs_catch2.h>

TEST_CASE("QSslCertificate traits", "[qsslcertificate]")
{
#ifdef QT_SSL
   REQUIRE(std::is_copy_constructible_v<QSslCertificate> == true);
   REQUIRE(std::is_move_constructible_v<QSslCertificate> == true);

   REQUIRE(std::is_copy_assignable_v<QSslCertificate> == true);
   REQUIRE(std::is_move_assignable_v<QSslCertificate> == true);

   REQUIRE(std::is_nothrow_move_constructible_v<QSslCertificate> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QSslCertificate> == false);

   REQUIRE(std::has_virtual_destructor_v<QSslCertificate> == false);
#endif
}

TEST_CASE("QSslCertificate assignment", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslCertificate certificate_A(SslTestData::certificatePem(), QSsl::Pem);

   QSslCertificate certificate_B;
   certificate_B = certificate_A;

   REQUIRE(certificate_B == certificate_A);
   REQUIRE(certificate_B != QSslCertificate());
#endif
}

TEST_CASE("QSslCertificate certificate-empty", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   auto data = QByteArray();
   const QSslCertificate certificate(data);

   REQUIRE(certificate.isNull() == true);
#endif
}

TEST_CASE("QSslCertificate constructor", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslCertificate certificate;

   REQUIRE(certificate.isNull() == true);

   REQUIRE(certificate.publicKey().isNull() == true);
   REQUIRE(certificate.toDer().isEmpty()    == true);
   REQUIRE(certificate.toPem().isEmpty()    == true);
   REQUIRE(certificate.toText().isEmpty()   == true);

   //
   certificate.clear();

   REQUIRE(certificate.isNull() == true);
#endif
}

TEST_CASE("QSslCertificate fromData-fromDevice", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QByteArray pem = SslTestData::certificatePem();
   const QList<QSslCertificate> fromData = QSslCertificate::fromData(pem, QSsl::Pem);

   REQUIRE(fromData.size() == 1);
   REQUIRE(fromData.first().isNull() == false);

   //
   QByteArray deviceData = pem;
   QBuffer buffer(&deviceData);

   REQUIRE(buffer.open(QIODevice::ReadOnly) == true);

   //
   const QList<QSslCertificate> fromDevice = QSslCertificate::fromDevice(&buffer, QSsl::Pem);

   REQUIRE(fromDevice.size() == 1);
   REQUIRE(fromDevice.first() == fromData.first());
#endif
}

TEST_CASE("QSslCertificate pem-invalidData", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   const QByteArray data("This is not a valid PEM certificate");
   QSslCertificate certificate(data, QSsl::Pem);

   REQUIRE(certificate.isNull() == true);

   REQUIRE(certificate.publicKey().isNull() == true);
   REQUIRE(certificate.toDer().isEmpty()    == true);
   REQUIRE(certificate.toPem().isEmpty()    == true);
   REQUIRE(certificate.toText().isEmpty()   == true);
#endif
}

TEST_CASE("QSslCertificate pem-validData", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   const QByteArray pem = SslTestData::certificatePem();
   const QSslCertificate certificate(pem, QSsl::Pem);

   REQUIRE(certificate.isNull() == false);

   REQUIRE(certificate.publicKey().isNull() == false);
   REQUIRE(certificate.toPem().isEmpty()    == false);
   REQUIRE(certificate.toDer().isEmpty()    == false);
   REQUIRE(certificate.toText().isEmpty()   == false);

   //
   const QSslCertificate fromDer(certificate.toDer(), QSsl::Der);

   REQUIRE(fromDer.isNull() == false);
   REQUIRE(fromDer == certificate);
#endif
}

TEST_CASE("QSslCertificate subject-information", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslCertificate certificate(SslTestData::certificatePem(), QSsl::Pem);

   REQUIRE(certificate.subjectInfo(QSslCertificate::CommonName).contains("catch2.test") == true);
   REQUIRE(certificate.subjectInfo(QSslCertificate::Organization).contains("CopperSpice Test") == true);

   REQUIRE(certificate.effectiveDate().isValid() == true);
   REQUIRE(certificate.expiryDate().isValid() == true);
   REQUIRE(certificate.isNull() == false);
   REQUIRE(certificate.isSelfSigned() == true);
   REQUIRE(certificate.issuerInfo(QSslCertificate::CommonName).contains("catch2.test") == true);
   REQUIRE(certificate.publicKey().isNull() == false);

   REQUIRE(certificate.serialNumber().isEmpty() == false);
   REQUIRE(certificate.version().isEmpty() == false);

   REQUIRE(certificate.digest(QCryptographicHash::Sha256).isEmpty() == false);
#endif
}

TEST_CASE("QSslCertificate swap", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
      return;
   }

   const QSslCertificate certificate_A(SslTestData::certificatePem(), QSsl::Pem);

   QSslCertificate certificate_B;
   certificate_B = certificate_A;

   QSslCertificate certificate_C;
   certificate_B.swap(certificate_C);

   REQUIRE(certificate_B.isNull() == true);
   REQUIRE(certificate_C == certificate_A);

   certificate_C.clear();
   REQUIRE(certificate_C.isNull() == true);
#endif
}

TEST_CASE("QSslCertificate validity-dates", "[qsslcertificate]")
{
#ifdef QT_SSL
   if (! QSslSocket::supportsSsl()) {
     return;
   }

   QSslCertificate certificate;

   REQUIRE(certificate.effectiveDate().isValid() == false);
   REQUIRE(certificate.expiryDate().isValid() == false);
#endif
}
