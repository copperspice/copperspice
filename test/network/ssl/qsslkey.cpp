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

   QSslKey key_A;
   QSslKey key_B(key_A);

   REQUIRE(key_A.isNull() == true);
   REQUIRE(key_B.isNull() == true);

   REQUIRE(key_A == key_B);
#endif
}

TEST_CASE("QSslKey data", "[qsslkey]")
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
