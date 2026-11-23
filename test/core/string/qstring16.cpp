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

#include <qregularexpression.h>
#include <qstring16.h>

#include <cs_catch2.h>

TEST_CASE("QString16 traits", "[qstring16]")
{
   REQUIRE(std::is_copy_constructible_v<QString16> == true);
   REQUIRE(std::is_move_constructible_v<QString16> == true);

   REQUIRE(std::is_copy_assignable_v<QString16> == true);
   REQUIRE(std::is_move_assignable_v<QString16> == true);

   REQUIRE(std::has_virtual_destructor_v<QString16> == false);
}

TEST_CASE("QString16 append", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig";

   str.append(" went to lunch");

   REQUIRE(str == "A wacky fox and sizeable pig went to lunch");
}

TEST_CASE("QString16 u8_append", "[qstring16]")
{
   QString16 str = u8"A wacky fox and sizeable pig";

   str.append(u8" went to lunch");

   REQUIRE(str == u8"A wacky fox and sizeable pig went to lunch");
}

TEST_CASE("QString16 u16_append", "[qstring16]")
{
   QString16 str = u"A wacky fox and sizeable pig";

   str.append(u" went to lunch");

   REQUIRE(str == u"A wacky fox and sizeable pig went to lunch");
}

TEST_CASE("QString16 u32_append", "[qstring16]")
{
   QString16 str = U"A wacky fox and sizeable pig";

   str.append(U" went to lunch");

   REQUIRE(str == U"A wacky fox and sizeable pig went to lunch");
}

TEST_CASE("QString16 u8_constructor", "[qstring16]")
{
   {
      QString16 str = u8"On a clear day you can see forever";

      REQUIRE(str == u8"On a clear day you can see forever");
   }

   {
      const char8_t *data = u8"A wacky fox and sizeable pig";
      QString16 str = data;

      REQUIRE(str == "A wacky fox and sizeable pig");
   }
}

TEST_CASE("QString16 u16_constructor", "[qstring16]")
{
   QString16 str = u"On a clear day you can see forever";

   REQUIRE(str == u"On a clear day you can see forever");
}

TEST_CASE("QString16 u32_constructor", "[qstring16]")
{
   QString16 str = U"On a clear day you can see forever";

   REQUIRE(str == U"On a clear day you can see forever");
}

TEST_CASE("QString16 utf8_constructor", "[qstring16]")
{
   QString16 str = "!ä";

   REQUIRE(str.length() ==  2);

   REQUIRE(str[0].unicode() == char32_t(33));
   REQUIRE(str[1].unicode() == char32_t(228));
}

TEST_CASE("QString16 begin_end", "[qstring16]")
{
   QString16 str = "On a clear day you can see forever";

   {
      auto iterBegin = str.begin();
      auto iterEnd   = str.end();

      REQUIRE(*iterBegin == 'O');
      REQUIRE(*(iterEnd - 1) == 'r');
   }

   {
      auto iterBegin = str.constBegin();
      auto iterEnd   = str.constEnd();

      REQUIRE(*iterBegin == 'O');
      REQUIRE(*(iterEnd - 1) == 'r');
   }

   {
      auto iterBegin = str.cbegin();
      auto iterEnd   = str.cend();

      REQUIRE(*iterBegin == 'O');
      REQUIRE(*(iterEnd - 1) == 'r');
   }

   {
      QString16::const_iterator iter = str.begin();

      REQUIRE(iter == str.cbegin());
      REQUIRE(iter != str.cend());

      REQUIRE(iter == str.begin());
   }
}

TEST_CASE("QString16 chop", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig";

   SECTION ("chop_a") {
      str.chop(8);
      REQUIRE(str == "A wacky fox and size");
   }

   SECTION ("chop_b") {
      str.chop(25);
      REQUIRE(str == "A w");
   }

   SECTION ("chop_c") {
      str.chop(27);
      REQUIRE(str == "A");
   }

   SECTION ("chop_d") {
      str.chop(28);
      REQUIRE(str == "");
   }

   SECTION ("chop_e") {
      str.chop(50);
      REQUIRE(str == "");
   }
}

TEST_CASE("QString16 clear", "[qstring16]")
{
   QString16 str = "On a clear day you can see forever";

   str.clear();

   REQUIRE(str.length() == 0);
}

TEST_CASE("QString16 comparison", "[qstring16]")
{
   QString16 str1 = "grapes";
   QString16 str2 = "apples";

   REQUIRE("apples" < str1);
   REQUIRE(! (str1 < "apples"));

   REQUIRE("apples" <= str1);
   REQUIRE(! (str1 <= "apples"));

   REQUIRE(! ("apples" > str1));
   REQUIRE(str1 > "apples");

   REQUIRE(! ("apples" >= str1));
   REQUIRE(str1 >= "apples");

   //
   REQUIRE(str2 < str1);
   REQUIRE(! (str1 < str2));

   REQUIRE(str2 <= str1);
   REQUIRE(! (str1 <= str2));

   REQUIRE(! (str2 > str1));
   REQUIRE(str1 > str2);

   REQUIRE(! (str2 >= str1));
   REQUIRE(str1 >= str2);
}

TEST_CASE("QString16 comparison_case", "[qstring16]")
{
   QString16 str1 = "apple";
   QString16 str2 = "APPLE";

   REQUIRE(str1.compare(str2, Qt::CaseInsensitive) == 0);
   REQUIRE(str1.compare(str2, Qt::CaseSensitive) == 1);
}

TEST_CASE("QString16 contains", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   REQUIRE(str.contains("jumped") == true);
   REQUIRE(str.contains("lunch")  == false);

   REQUIRE(str.contains('x') == true);
   REQUIRE(str.contains('q') == false);

   REQUIRE(str.contains("jUmpeD", Qt::CaseInsensitive) == true);
}

TEST_CASE("QString16 u8_contains", "[qstring16]")
{
   QString16 str = u8"A wacky fox and sizeable pig jumped halfway over a blue moon";

   REQUIRE(str.contains(u8"jumped") == true);
   REQUIRE(str.contains(u8"lunch")  == false);

   REQUIRE(str.contains(u8'x') == true);
   REQUIRE(str.contains(u8'q') == false);
}

TEST_CASE("QString16 copy_assign", "[qstring16]")
{
   QString16 data_a("A wacky fox and sizeable pig jumped halfway over a blue moon");
   QString16 data_b(data_a);

   REQUIRE(data_a == data_b);
   REQUIRE(data_b == QString16("A wacky fox and sizeable pig jumped halfway over a blue moon"));

   //
   QString16 data_c;
   data_c = data_a;

   REQUIRE(data_a == data_c);
   REQUIRE(data_c == QString16("A wacky fox and sizeable pig jumped halfway over a blue moon"));
}

TEST_CASE("QString16 count", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   REQUIRE(str.count("o") == 4);
   REQUIRE(str.count("q") == 0);

   REQUIRE(str.count('a', Qt::CaseInsensitive) == 7);
}

TEST_CASE("QString16 u8_count", "[qstring16]")
{
   QString16 str = u8"A wacky fox and sizeable pig jumped halfway over a blue moon";

   REQUIRE(str.count(u8"o") == 4);
   REQUIRE(str.count(u8"q") == 0);
}

TEST_CASE("QString16 empty", "[qstring16]")
{
   QString16 str;

   REQUIRE(str.isEmpty() == true);
   REQUIRE(str.constData()[0] == '\0');

   REQUIRE(str.constBegin() == str.constEnd());
   REQUIRE(str.cbegin() == str.cend());
   REQUIRE(str.begin() == str.end());
}

TEST_CASE("QString16 ends_with", "[qstring16]")
{
   QString16 str1 = "apple";
   QString16 str2 = "APPLE";

   {
      REQUIRE(str1.endsWith('e', Qt::CaseInsensitive) == true);
      REQUIRE(str1.endsWith('e', Qt::CaseSensitive) == true);
      REQUIRE(str1.endsWith('E', Qt::CaseSensitive) == false);

      REQUIRE(str1.endsWith('t', Qt::CaseInsensitive) == false);

      REQUIRE(str2.endsWith('e', Qt::CaseInsensitive) == true);
      REQUIRE(str2.endsWith('e', Qt::CaseSensitive) == false);
      REQUIRE(str2.endsWith('E', Qt::CaseSensitive) == true);
   }

   {
      REQUIRE(str1.endsWith("le", Qt::CaseInsensitive) == true);
      REQUIRE(str1.endsWith("le", Qt::CaseSensitive) == true);
      REQUIRE(str1.endsWith("LE", Qt::CaseSensitive) == false);

      REQUIRE(str2.endsWith("le", Qt::CaseInsensitive) == true);
      REQUIRE(str2.endsWith("le", Qt::CaseSensitive) == false);
      REQUIRE(str2.endsWith("LE", Qt::CaseSensitive) == true);
   }
}

TEST_CASE("QString16 find", "[qstring16]")
{
   QString16 str = "On a clear day you can see forever";

   int index = str.find("day");
   REQUIRE(str.mid(index) == "day you can see forever");

   //
   auto iter = str.find_fast("day");

   REQUIRE(QString16(iter, str.end()) == "day you can see forever");
}

TEST_CASE("QString16 last_index_of", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   int position;

   //
   position = str.lastIndexOf('w');
   REQUIRE(position == 40);

   position = str.lastIndexOf("size");
   REQUIRE(position == 16);

   //
   str = "banana";

   position = str.lastIndexOf("a");
   REQUIRE(position == 5);

   position = str.lastIndexOf("a", 4);
   REQUIRE(position == 3);

   position = str.lastIndexOf("a", 2);
   REQUIRE(position == 1);

   //
   position = str.lastIndexOf('a');
   REQUIRE(position == 5);

   position = str.lastIndexOf('a', 4);
   REQUIRE(position == 3);

   position = str.lastIndexOf('a', 2);
   REQUIRE(position == 1);

   //
   position = str.lastIndexOf("an");
   REQUIRE(position == 3);

   position = str.lastIndexOf("an", 2);
   REQUIRE(position == 1);

   position = str.lastIndexOf("an", 0);
   REQUIRE(position == -1);

   position = str.lastIndexOf("xyz");
   REQUIRE(position == -1);

   //
   str = "ABCDEFG";

   position = str.lastIndexOf('A');
   REQUIRE(position == 0);

   position = str.lastIndexOf('A', 0);
   REQUIRE(position == 0);

   position = str.lastIndexOf('A', 1);
   REQUIRE(position == 0);

   position = str.lastIndexOf('E');
   REQUIRE(position == 4);

   position = str.lastIndexOf('G', -1);
   REQUIRE(position == 6);

   position = str.lastIndexOf('E', 2);
   REQUIRE(position == -1);

   position = str.lastIndexOf('E', 5);
   REQUIRE(position == 4);

   position = str.lastIndexOf('E', 4);
   REQUIRE(position == 4);

   position = str.lastIndexOf('E', -1);
   REQUIRE(position == 4);

   position = str.lastIndexOf('E', -3);
   REQUIRE(position == 4);

   position = str.lastIndexOf('E', -6);
   REQUIRE(position == -1);

   position = str.lastIndexOf('A', -7);
   REQUIRE(position == 0);

   position = str.lastIndexOf('E', -20);
   REQUIRE(position == -1);

   //
   position = str.lastIndexOf("DEF", 4);
   REQUIRE(position == 3);

   position = str.lastIndexOf("ABCDEF", 0);
   REQUIRE(position == 0);

   position = str.lastIndexOf("E");
   REQUIRE(position == 4);

   position = str.lastIndexOf("E", 2);
   REQUIRE(position == -1);

   position = str.lastIndexOf("G", -1);
   REQUIRE(position == 6);

   position = str.lastIndexOf("E", 5);
   REQUIRE(position == 4);

   position = str.lastIndexOf("E", -1);
   REQUIRE(position == 4);

   position = str.lastIndexOf("E", -3);
   REQUIRE(position == 4);

   position = str.lastIndexOf("E", -6);
   REQUIRE(position == -1);

   position = str.lastIndexOf("A", -7);
   REQUIRE(position == 0);

   position = str.lastIndexOf("E", -20);
   REQUIRE(position == -1);

   //
   position = str.lastIndexOf("DE");
   REQUIRE(position == 3);

   position = str.lastIndexOf("DE", 6);
   REQUIRE(position == 3);

   position = str.lastIndexOf("DE", 3);
   REQUIRE(position == 3);

   position = str.lastIndexOf("DE", 2);
   REQUIRE(position == -1);

   position = str.lastIndexOf("DE", -1);
   REQUIRE(position == 3);

   position = str.lastIndexOf("DE", -4);
   REQUIRE(position == 3);

   position = str.lastIndexOf("DE", -5);
   REQUIRE(position == -1);

   //
   position = str.lastIndexOf(QString16());
   REQUIRE(position == 6);

   position = str.lastIndexOf(QString16(), 2);
   REQUIRE(position == 2);

   position = str.lastIndexOf(QString16(), -7);
   REQUIRE(position == 0);

   position = str.lastIndexOf(QString16(), -8);
   REQUIRE(position == -1);

   position = str.lastIndexOf(QString16(), 20);
   REQUIRE(position == -1);

   position = str.lastIndexOf(QString16(), -5);
   REQUIRE(position == 2);

   position = str.lastIndexOf(QString16(), -20);
   REQUIRE(position == -1);

   //
   QString16 strEmpty;

   position = strEmpty.lastIndexOf('a');
   REQUIRE(position == -1);

   position = strEmpty.lastIndexOf("a");
   REQUIRE(position == -1);

   position = strEmpty.lastIndexOf(QString16());
   REQUIRE(position == -1);

   //
   str = "aBcDeFg";

   position = str.lastIndexOf("BcD");
   REQUIRE(position == 1);

   position = str.lastIndexOf("bcd");
   REQUIRE(position == -1);

   position = str.lastIndexOf("Fg");
   REQUIRE(position == 5);

   position = str.lastIndexOf("fg");
   REQUIRE(position == -1);

   position = str.lastIndexOf("fg", -1, Qt::CaseInsensitive);
   REQUIRE(position == 5);

   position = str.lastIndexOf("BCD", -1, Qt::CaseInsensitive);
   REQUIRE(position == 1);

   position = str.lastIndexOf("EFG", 0, Qt::CaseInsensitive);
   REQUIRE(position == -1);

   position = str.lastIndexOf("xyz", -1, Qt::CaseInsensitive);
   REQUIRE(position == -1);
}

TEST_CASE("QString16 last_index_of_ignore_case", "[qstring16]")
{
   QString16 str = "A wacky FOX and sizeable pig Jumped halfway over a blue moon";

   int position;

   position = str.lastIndexOf("fox", -1, Qt::CaseInsensitive);
   REQUIRE(position == 8);

   position = str.lastIndexOf("FOX", -1, Qt::CaseInsensitive);
   REQUIRE(position == 8);

   position = str.lastIndexOf("PIG", -1, Qt::CaseInsensitive);
   REQUIRE(position == 25);

   position = str.lastIndexOf("JUMPED", -1, Qt::CaseInsensitive);
   REQUIRE(position == 29);

   position = str.lastIndexOf("jumped", 28, Qt::CaseInsensitive);
   REQUIRE(position == -1);

   position = str.lastIndexOf("jumped", 29, Qt::CaseSensitive);
   REQUIRE(position == -1);
}

TEST_CASE("QString16 index_of_fast", "[qstring16]")
{
   QString16 str = "On a clear Day\0 you can see forever";

   //
   auto iter = str.indexOfFast("dAY", str.cbegin());
   REQUIRE(QString16(iter, str.end()) == QString16());

   iter = str.indexOfFast("dAY", str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == "Day\0 you can see forever");

   iter = str.indexOfFast("dAY", str.cend());
   REQUIRE(QString16(iter, str.end()) == QString16());

   iter = str.indexOfFast("dAY", str.cend(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == QString16());

   iter = str.indexOfFast("c", str.cbegin()+8, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == "can see forever");

   iter = str.indexOfFast("c", str.cend()-8, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == QString16());

   iter = str.indexOfFast("Day", str.cbegin());
   REQUIRE(QString16(iter, str.end()) == "Day\0 you can see forever");

   //
   iter = str.indexOfFast('f', str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == "forever");

   iter = str.indexOfFast('y', str.cbegin()+23, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == QString16());

   iter = str.indexOfFast('u', str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == "u can see forever");

   //
   str = "banana";

   iter = str.indexOfFast("a");
   REQUIRE(QString16(iter, str.end()) == "anana");

   iter = str.indexOfFast("a", str.cend()-4);
   REQUIRE(QString16(iter, str.end()) == "ana");

   iter = str.indexOfFast("a", str.cbegin()+2);
   REQUIRE(QString16(iter, str.end()) == "ana");

   //
   iter = str.indexOfFast('a');
   REQUIRE(QString16(iter, str.end()) == "anana");

   iter = str.indexOfFast('a', str.cend()-4);
   REQUIRE(QString16(iter, str.end()) == "ana");

   iter = str.indexOfFast('a',str.cbegin()+2);
   REQUIRE(QString16(iter, str.end()) == "ana");

   //
   iter = str.indexOfFast("an");
   REQUIRE(QString16(iter, str.end()) == "anana");

   iter = str.indexOfFast("an", str.cbegin()+2);
   REQUIRE(QString16(iter, str.end()) == "ana");

   iter = str.indexOfFast("an", str.cend());
   REQUIRE(iter == str.cend());

   iter = str.indexOfFast("xyz");
   REQUIRE(iter == str.cend());

   //
   str = "ABCDEFG";

   iter = str.indexOfFast('D', str.begin(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.end()) == "DEFG");

   iter = str.indexOfFast('C', str.begin());
   REQUIRE(*iter == 'C');

   iter = str.indexOfFast('C', str.cend());
   REQUIRE(iter == str.cend());

   iter = str.indexOfFast("D", str.begin());
   REQUIRE(QString16(iter, str.end()) == "DEFG");

   iter = str.indexOfFast("D", str.end());
   REQUIRE(iter == str.cend());
   //
   iter = str.indexOfFast(QString16());
   REQUIRE(QString16(iter, str.cend()) == "ABCDEFG");

   iter = str.indexOfFast(QString16(), str.cbegin()+2);
   REQUIRE(QString16(iter, str.cend()) == "CDEFG");

   iter = str.indexOfFast(QString16(), str.cend()-7);
   REQUIRE(QString16(iter, str.cend()) == "ABCDEFG");

   iter = str.indexOfFast(QString16(), str.cend()-5);
   REQUIRE(QString16(iter, str.cend()) == "CDEFG");

   //
   QString16 strEmpty;

   iter = strEmpty.indexOfFast('a');
   REQUIRE(iter == strEmpty.cend());

   iter = strEmpty.indexOfFast("a");
   REQUIRE(iter == strEmpty.cend());

   iter = strEmpty.indexOfFast(QString16());
   REQUIRE(iter == strEmpty.cend());

   //
   str = "aBcDeFg";

   iter = str.indexOfFast("BcD");
   REQUIRE(QString16(iter, str.cend()) == "BcDeFg");

   iter = str.indexOfFast("bcd");
   REQUIRE(iter == str.cend());

   iter = str.indexOfFast("Fg");
   REQUIRE(QString16(iter, str.cend()) == "Fg");

   iter = str.indexOfFast("fg");
   REQUIRE(iter == str.cend());

   iter = str.indexOfFast("fg", str.cbegin()+1, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "Fg");

   iter = str.indexOfFast("BCD", str.cend()-1, Qt::CaseInsensitive);
   REQUIRE(iter == str.cend());

   iter = str.indexOfFast("EFG", str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "eFg");

   iter = str.indexOfFast("xyz", str.cend()-1, Qt::CaseInsensitive);
   REQUIRE(iter == str.cend());
}

TEST_CASE("QString16 last_index_of_fast", "[qstring16]")
{
   QString16 str = "On a clear Day\0 you can see forever";

   //
   auto iter = str.lastIndexOfFast("dAY", str.cbegin());
   REQUIRE(QString16(iter, str.cend()) == QString16());

   iter = str.lastIndexOfFast("dAY", str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == QString16());

   iter = str.lastIndexOfFast("dAY", str.cend());
   REQUIRE(QString16(iter, str.cend()) == QString16());

   iter = str.lastIndexOfFast("dAY", str.cend(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "Day\0 you can see forever");

   iter = str.lastIndexOfFast("c", str.cbegin()+5, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == QString16());

   iter = str.lastIndexOfFast("c", str.end()-5, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "can see forever");

   iter = str.lastIndexOfFast("Day", str.cbegin());
   REQUIRE(QString16(iter, str.cend()) == QString16());

   //
   iter = str.lastIndexOfFast('f', str.cend(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "forever");

   iter = str.lastIndexOfFast('y', str.cend()-23, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == QString16());

   iter = str.lastIndexOfFast('y', str.cend(), Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "you can see forever");

   //
   str = "banana";

   iter = str.lastIndexOfFast("a");
   REQUIRE(QString16(iter, str.cend()) == "a");

   iter = str.lastIndexOfFast("a", str.cend()-4);
   REQUIRE(QString16(iter, str.cend()) == "anana");

   iter = str.lastIndexOfFast("a", str.cbegin()+2);
   REQUIRE(QString16(iter, str.cend()) == "anana");

   //
   iter = str.lastIndexOfFast('a');
   REQUIRE(QString16(iter, str.cend()) == "a");

   iter = str.lastIndexOfFast('a', str.cend()-4);
   REQUIRE(QString16(iter, str.cend()) == "anana");

   iter = str.lastIndexOfFast('a',str.cbegin()+2);
   REQUIRE(QString16(iter, str.cend()) == "anana");

   //
   iter = str.lastIndexOfFast("an");
   REQUIRE(QString16(iter, str.cend()) == "ana");

   iter = str.lastIndexOfFast("an", str.cbegin()+2);
   REQUIRE(QString16(iter, str.cend()) == "anana");

   iter = str.lastIndexOfFast("an", str.cend());
   REQUIRE(QString16(iter, str.cend()) == "ana");

   iter = str.lastIndexOfFast("xyz");
   REQUIRE(iter == str.cend());

   //
   str = "ABCDEFG";

   iter = str.lastIndexOfFast('D', str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast('C', str.begin());
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast('C', str.cend());
   REQUIRE(*iter == 'C');

   iter = str.lastIndexOfFast("D", str.begin());
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast("D", str.end());
   REQUIRE(QString16(iter, str.cend()) == "DEFG");

   //
   iter = str.lastIndexOfFast(QString16());
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast(QString16(), str.cbegin()+2);
   REQUIRE(QString16(iter, str.cend()) == "CDEFG");

   iter = str.lastIndexOfFast(QString16(), str.cend()-7);
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast(QString16(), str.cend()-5);
   REQUIRE(QString16(iter, str.cend()) == "CDEFG");

   //
   QString16 strEmpty;

   iter = strEmpty.lastIndexOfFast('a');
   REQUIRE(iter == strEmpty.cend());

   iter = strEmpty.lastIndexOfFast("a");
   REQUIRE(iter == strEmpty.cend());

   iter = strEmpty.lastIndexOfFast(QString16());
   REQUIRE(iter == strEmpty.cend());

   //
   str = "aBcDeFg";

   iter = str.lastIndexOfFast("BcD");
   REQUIRE(QString16(iter, str.cend()) == "BcDeFg");

   iter = str.lastIndexOfFast("bcd");
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast("Fg");
   REQUIRE(QString16(iter, str.cend()) == "Fg");

   iter = str.lastIndexOfFast("fg");
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast("fg", str.cbegin()+1, Qt::CaseInsensitive);
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast("BCD", str.cend()-1, Qt::CaseInsensitive);
   REQUIRE(QString16(iter, str.cend()) == "BcDeFg");

   iter = str.lastIndexOfFast("EFG", str.cbegin(), Qt::CaseInsensitive);
   REQUIRE(iter == str.cend());

   iter = str.lastIndexOfFast("xyz", str.cend()-1, Qt::CaseInsensitive);
   REQUIRE(iter == str.cend());
}

TEST_CASE("QString16 index_of", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   int position;

   position = str.indexOf('w');
   REQUIRE(position == 2);

   position = str.indexOf("size");
   REQUIRE(position == 16);

   //
   str = "banana";

   position = str.indexOf("a");
   REQUIRE(position == 1);

   position = str.indexOf("a", 4);
   REQUIRE(position == 5);

   position = str.indexOf("a", 2);
   REQUIRE(position == 3);

   //
   position = str.indexOf('a');
   REQUIRE(position == 1);

   position = str.indexOf('a', 4);
   REQUIRE(position == 5);

   position = str.indexOf('a', 2);
   REQUIRE(position == 3);

   //
   position = str.indexOf("an");
   REQUIRE(position == 1);

   position = str.indexOf("an", 2);
   REQUIRE(position == 3);

   position = str.indexOf("an", 0);
   REQUIRE(position == 1);

   position = str.indexOf("xyz");
   REQUIRE(position == -1);

   //
   str = "ABCDEFG";

   position = str.indexOf('A');
   REQUIRE(position == 0);

   position = str.indexOf('A', 0);
   REQUIRE(position == 0);

   position = str.indexOf('A', 1);
   REQUIRE(position == -1);

   position = str.indexOf('E');
   REQUIRE(position == 4);

   position = str.indexOf('G', -1);
   REQUIRE(position == 6);

   position = str.indexOf('E', 2);
   REQUIRE(position == 4);

   position = str.indexOf('E', 5);
   REQUIRE(position == -1);

   position = str.indexOf('E', 4);
   REQUIRE(position == 4);

   position = str.indexOf('E', -1);
   REQUIRE(position == -1);

   position = str.indexOf('E', -3);
   REQUIRE(position == 4);

   position = str.indexOf('E', -6);
   REQUIRE(position == 4);

   position = str.indexOf('A', -7);
   REQUIRE(position == 0);

   position = str.indexOf('E', -20);
   REQUIRE(position == -1);

   //
   position = str.indexOf("DEF", 4);
   REQUIRE(position == -1);

   position = str.indexOf("ABCDEF", 0);
   REQUIRE(position == 0);

   position = str.indexOf("E");
   REQUIRE(position == 4);

   position = str.indexOf("E", 2);
   REQUIRE(position == 4);

   position = str.indexOf("G", -1);
   REQUIRE(position == 6);

   position = str.indexOf("E", 5);
   REQUIRE(position == -1);

   position = str.indexOf("E", -1);
   REQUIRE(position == -1);

   position = str.indexOf("E", -3);
   REQUIRE(position == 4);

   position = str.indexOf("E", -6);
   REQUIRE(position == 4);

   position = str.indexOf("A", -7);
   REQUIRE(position == 0);

   position = str.indexOf("E", -20);
   REQUIRE(position == -1);

   //
   position = str.indexOf("DE");
   REQUIRE(position == 3);

   position = str.indexOf("DE", 6);
   REQUIRE(position == -1);

   position = str.indexOf("DE", 3);
   REQUIRE(position == 3);

   position = str.indexOf("DE", 2);
   REQUIRE(position == 3);

   position = str.indexOf("DE", -1);
   REQUIRE(position == -1);

   position = str.indexOf("DE", -4);
   REQUIRE(position == 3);

   position = str.indexOf("DE", -5);
   REQUIRE(position == 3);

   //
   position = str.indexOf(QString16());
   REQUIRE(position == 0);

   position = str.indexOf(QString16(), 2);
   REQUIRE(position == 2);

   position = str.indexOf(QString16(), -7);
   REQUIRE(position == 0);

   position = str.indexOf(QString16(), -8);
   REQUIRE(position == -1);

   position = str.indexOf(QString16(), 20);
   REQUIRE(position == -1);

   position = str.indexOf(QString16(), -5);
   REQUIRE(position == 2);

   position = str.indexOf(QString16(), -20);
   REQUIRE(position == -1);

   //
   QString16 strEmpty;

   position = strEmpty.indexOf('a');
   REQUIRE(position == -1);

   position = strEmpty.indexOf("a");
   REQUIRE(position == -1);

   position = strEmpty.indexOf(QString16());
   REQUIRE(position == 0);

   //
   str = "aBcDeFg";

   position = str.indexOf("BcD");
   REQUIRE(position == 1);

   position = str.indexOf("bcd");
   REQUIRE(position == -1);

   position = str.indexOf("Fg");
   REQUIRE(position == 5);

   position = str.indexOf("fg");
   REQUIRE(position == -1);

   position = str.indexOf("bcd", 0, Qt::CaseInsensitive);
   REQUIRE(position == 1);

   position = str.indexOf("BCD", 0, Qt::CaseInsensitive);
   REQUIRE(position == 1);

   position = str.indexOf("EFG", 0, Qt::CaseInsensitive);
   REQUIRE(position == 4);

   position = str.indexOf("xyz", 0, Qt::CaseInsensitive);
   REQUIRE(position == -1);
}

TEST_CASE("QString16 index_of_ignore_case", "[qstring16]")
{
   QString16 str = "A wacky FOX and sizeable pig Jumped halfway over a blue moon";

   int position;

   position = str.indexOf("fox", 0, Qt::CaseInsensitive);
   REQUIRE(position == 8);

   position = str.indexOf("FOX", 0, Qt::CaseInsensitive);
   REQUIRE(position == 8);

   position = str.indexOf("pig", 0, Qt::CaseInsensitive);
   REQUIRE(position == 25);

   position = str.indexOf("PIG", 0, Qt::CaseInsensitive);
   REQUIRE(position == 25);

   position = str.indexOf("jumped", 0, Qt::CaseInsensitive);
   REQUIRE(position == 29);

   position = str.indexOf("Jumped", 0, Qt::CaseInsensitive);
   REQUIRE(position == 29);

   position = str.indexOf("JUMPED", 0, Qt::CaseInsensitive);
   REQUIRE(position == 29);
}

TEST_CASE("QString16 insert_str", "[qstring16]")
{
   QString16 str1 = "Sunday Tuesday";
   QString16 str2 = "Monday ";

   SECTION ("insert_a") {
      str1.insert(7, str2);
      REQUIRE(str1 == "Sunday Monday Tuesday");
   }

   SECTION ("insert_b") {
      str1.insert(str1.begin() + 7, str2);

      REQUIRE(str1 == "Sunday Monday Tuesday");
   }

   SECTION ("insert_c") {
      str1.insert(str1.begin() + 7, str2.begin(), str2.end());

      REQUIRE(str1 == "Sunday Monday Tuesday");
   }

   SECTION ("insert_d") {
      str1.insert(6, QChar('!'));

      REQUIRE(str1 == "Sunday! Tuesday");
   }

   SECTION ("insert_e") {
      QChar32 data[] = {'M', 'o', 'n', 'd', 'a', 'y', ' '};

      str1.insert(7, data, std::size(data));
      REQUIRE(str1 == "Sunday Monday Tuesday");
   }
}

TEST_CASE("QString16 justify", "[qstring16]")
{
   QString16 str = "grapefruit";

   SECTION ("left justify") {
      str = str.leftJustified(15, 'X');
      REQUIRE(str == "grapefruitXXXXX");

      str = str.leftJustified(12, 'X', true);
      REQUIRE(str == "grapefruitXX");
   }

   SECTION ("right justify") {
      str = str.rightJustified(15, 'Y');
      REQUIRE(str == "YYYYYgrapefruit");
   }
}

TEST_CASE("QString16 left_right", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   REQUIRE(str.left(11)   == "A wacky fox");
   REQUIRE(str.right(11)  == "a blue moon");

   REQUIRE(str.mid(16, 8) == "sizeable");

   REQUIRE(str.remaining(36)  == "halfway over a blue moon");
}

TEST_CASE("QString16 length", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   REQUIRE(str.length() == 60);
   REQUIRE(str.size() == 60);
}

TEST_CASE("QString16 u8_length", "[qstring16]")
{
   QString16 str = u8"!ä";

   REQUIRE(str.length() ==  2);
   REQUIRE(str.size()   ==  2);

   REQUIRE(str[0].unicode() == char32_t(33));
   REQUIRE(str[1].unicode() == char32_t(228));
}

TEST_CASE("QString16 u16_length", "[qstring16]")
{
   QString16 str = u"!ä";

   REQUIRE(str.length() ==  2);

   REQUIRE(str[0].unicode() == char32_t(33));
   REQUIRE(str[1].unicode() == char32_t(228));
}

TEST_CASE("QString16 u32_length", "[qstring16]")
{
   QString16 str = U"!ä";

   REQUIRE(str.length() == 2);

   REQUIRE(str[0].unicode() == char32_t(33));
   REQUIRE(str[1].unicode() == char32_t(228));
}

TEST_CASE("QString16 move_assign", "[qstring16]")
{
   QString16 data_a("A wacky fox and sizeable pig jumped halfway over a blue moon");
   QString16 data_b(std::move(data_a));

   REQUIRE(data_b == QString16("A wacky fox and sizeable pig jumped halfway over a blue moon"));

   //
   QString16 data_c;
   data_c = std::move(data_b);

   REQUIRE(data_c == QString16("A wacky fox and sizeable pig jumped halfway over a blue moon"));
}

TEST_CASE("QString16 normalized", "[qstring16]")
{
   QString16 str1;
   QString16 str2;

   {
      // A with a circle over it, o with a hat   (composed)
      str1 = "\u00C5 \u00F4";
      str2 = str1.normalized( QString16::NormalizationForm_C );

      REQUIRE(str2 == "\u00C5 \u00F4");
   }

   {
      // A with a circle over it, o with a hat  (composed)
      str1 = "\u00C5 \u00F4";
      str2 = str1.normalized( QString16::NormalizationForm_D );

      REQUIRE(str2 == "A\u030a o\u0302");
   }

   {
      // A with a circle over it, o with a hat  (decomposed)
      str1 = "A\u030a o\u0302";
      str2 = str1.normalized( QString16::NormalizationForm_C );

      REQUIRE(str2 == "\u00C5 \u00F4");
   }

   {
      // A with a circle over it, o with a hat  (decomposed)
      str1 = "A\u030a o\u0302";
      str2 = str1.normalized( QString16::NormalizationForm_D );

      REQUIRE(str2 == "A\u030a o\u0302");
   }
}

TEST_CASE("QString16 prepend", "[qstring16]")
{
   QString16 str = "a wacky fox and sizeable pig";

   str.prepend("One day, ");

   REQUIRE(str == "One day, a wacky fox and sizeable pig");
}

TEST_CASE("QString16 u8_prepend", "[qstring16]")
{
   QString16 str = u8"a wacky fox and sizeable pig";

   str.prepend(u8"One day, ");

   REQUIRE(str == u8"One day, a wacky fox and sizeable pig");
}

TEST_CASE("QString16 remove", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   SECTION ("remove a") {
      str = str.remove(2, 14);
      REQUIRE(str == "A sizeable pig jumped halfway over a blue moon");
   }

   SECTION ("remove b") {
      str = str.remove("halfway ");
      REQUIRE(str == "A wacky fox and sizeable pig jumped over a blue moon");
   }

   SECTION ("remove c") {
      str = str.remove("SizeAble", Qt::CaseInsensitive);
      REQUIRE(str == "A wacky fox and  pig jumped halfway over a blue moon");
   }

   SECTION ("remove d") {
      str = str.remove(QChar32('a'));
      REQUIRE(str == "A wcky fox nd sizeble pig jumped hlfwy over  blue moon");
   }

   SECTION ("remove e") {
      str = str.remove(QRegularExpression16("[aeiou]."));
      REQUIRE(str == "A wky f d sblp jp hfw  bl mn");
   }
}

TEST_CASE("QString16 repeated", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig";

   str = str.left(12).repeated(3);

   REQUIRE(str == "A wacky fox A wacky fox A wacky fox ");
}

TEST_CASE("QString16 replace_a", "[qstring16]")
{
   QString16 str = "A wacky fox went to lunch";

   str.replace(12, 13, "took a nap");

   REQUIRE(str == "A wacky fox took a nap");
}

TEST_CASE("QString16 replace_b", "[qstring16]")
{
   QString16 str1 = "ß";

   QString16 str2 = str1;
   str2.replace("ß", "Found eszett");

   REQUIRE(str2 == "Found eszett");
}

TEST_CASE("QString16 u8_replace_b", "[qstring16]")
{
   QString16 str1 = u8"ß";

   QString16 str2 = str1;
   str2.replace(u8"ß", u8"Found eszett");

   REQUIRE(str2 == u8"Found eszett");
}

TEST_CASE("QString16 replace_c", "[qstring16]")
{
   QString16 str = "cow";

   str.replace('c', "cr");

   REQUIRE(str == "crow");
}

TEST_CASE("QString16 replace_regex_a", "[qstring16]")
{
   QString16 str = "Sunday Monday Tuesday";

   QRegularExpression16 regExp("(da)y");

   {
      str.replace(regExp, "<\\0>");
      REQUIRE(str == "Sun<day> Mon<day> Tues<day>");
   }

   {
      str.replace(regExp, "\\1-\\1-\\1");
      REQUIRE(str == "Sun<da-da-da> Mon<da-da-da> Tues<da-da-da>");
   }
}

TEST_CASE("QString16 replace_regex_b", "[qstring16]")
{
   QString16 str = "Sunday Monday Tuesday";

   QRegularExpression16 regExp("\\b(\\w*)([ou])(\\w*)");

   str.replace(regExp, "(\\1--\\2--\\3)");
   REQUIRE(str == "(S--u--nday) (M--o--nday) (T--u--esday)");
}

TEST_CASE("QString16 rfind", "[qstring16]")
{
   QString16 str1 = "On a clear day you can see forever";

   {
      int index = str1.rfind("day");
      QString16 str2  = str1.mid(index);

      REQUIRE(str2 == "day you can see forever");
   }

   {
      auto iter  = str1.rfind_fast("day");
      QString16 str2(iter, str1.end());

      REQUIRE(str2 == "day you can see forever");
   }
}

TEST_CASE("QString16 section", "[qstring16]")
{
   QString16 str1 = "/usr/local/bin/myapp";

   {
      QString16 str2 = QStringParser::section(str1, ' ', 1, 2);
      REQUIRE(str2 == "" );
   }

   {
      QString16 str2 = QStringParser::section(str1, '/', 3, 4);
      REQUIRE(str2 == "bin/myapp" );
   }

   {
      QString16 str2 = QStringParser::section(str1, "/", 3, 4);
      REQUIRE(str2 == "bin/myapp" );
   }

   {
      QString16 str2 = str1.section('/', 3, 4);
      REQUIRE(str2 == "bin/myapp" );
   }

   {
      QString16 str2 = str1.section("/", 3, 4);
      REQUIRE(str2 == "bin/myapp" );
   }
}

TEST_CASE("QString16 starts_with", "[qstring16]")
{
   QString16 str1 = "apple";
   QString16 str2 = "APPLE";

  {
      REQUIRE(str1.startsWith('a', Qt::CaseInsensitive) == true);
      REQUIRE(str1.startsWith('a', Qt::CaseSensitive) == true);
      REQUIRE(str1.startsWith('A', Qt::CaseSensitive) == false);

      REQUIRE(str1.startsWith('t', Qt::CaseInsensitive) == false);

      REQUIRE(str2.startsWith('a', Qt::CaseInsensitive) == true);
      REQUIRE(str2.startsWith('a', Qt::CaseSensitive) == false);
      REQUIRE(str2.startsWith('A', Qt::CaseSensitive) == true);
   }

   {
      REQUIRE(str1.startsWith("ap", Qt::CaseInsensitive) == true);
      REQUIRE(str1.startsWith("ap", Qt::CaseSensitive) == true);
      REQUIRE(str1.startsWith("AP", Qt::CaseSensitive) == false);

      REQUIRE(str2.startsWith("ap", Qt::CaseInsensitive) == true);
      REQUIRE(str2.startsWith("ap", Qt::CaseSensitive) == false);
      REQUIRE(str2.startsWith("AP", Qt::CaseSensitive) == true);
   }
}

TEST_CASE("QString16 storage_iterators", "[qstring16]")
{
   QString16 str;

   REQUIRE(str.storage_begin()  == str.storage_end());
   REQUIRE(str.storage_rbegin() == str.storage_rend());

   str = "grape";
   REQUIRE(*str.storage_begin()  == 'g');
   REQUIRE(*str.storage_rbegin() == 'e');
   REQUIRE(str.storage_end() - str.storage_begin() == 5);

   // unicode 1F600, two storage units
   QString16 face = QString16(UCHAR('\U0001F600'));
   str = "grape" + face;

   REQUIRE(*(str.storage_end() - 3) == 'e');
   REQUIRE(*(str.storage_rbegin() + 2) == 'e');
}

TEST_CASE("QString16 u8_storage_iterators", "[qstring16]")
{
   QString16 str;

   REQUIRE(str.storage_begin()  == str.storage_end());
   REQUIRE(str.storage_rbegin() == str.storage_rend());

   str = u8"grape";
   REQUIRE(*str.storage_begin()  == u'g');
   REQUIRE(*str.storage_rbegin() == u'e');
   REQUIRE(str.storage_end() - str.storage_begin() == 5);

   // unicode 21B4, one storage units
   QString16 arrow(1, U'↴');

   str = u8"grape" + arrow;

   REQUIRE(*(str.storage_end() - 2) == u'e');
   REQUIRE(*(str.storage_rbegin() + 1) == u'e');
}

TEST_CASE("QString16 u16_storage_iterators", "[qstring16]")
{
   QString16 str;

   REQUIRE(str.storage_begin()  == str.storage_end());
   REQUIRE(str.storage_rbegin() == str.storage_rend());

   str = u"grape";
   REQUIRE(*str.storage_begin()  == u'g');
   REQUIRE(*str.storage_rbegin() == u'e');
   REQUIRE(str.storage_end() - str.storage_begin() == 5);

   // unicode 21B4, one storage units
   QString16 arrow(1, U'↴');

   str = u"grape" + arrow;
   REQUIRE(*(str.storage_end() - 2) == u'e');
   REQUIRE(*(str.storage_rbegin() + 1) == u'e');
}

TEST_CASE("QString16 string_view", "[qstring16]")
{
   QString16 str("A wacky fox and sizeable pig jumped halfway over a blue moon");

   {
      QStringView16 view = str.leftView(20);
      REQUIRE(view == u"A wacky fox and size");
   }

   {
      QStringView16 view = str.rightView(11);
      REQUIRE(view == u"a blue moon");
   }
}

TEST_CASE("QString16 swap", "[qstring16]")
{
   QString16 str1 = "string one";
   QString16 str2 = "string two";

   swap(str1, str2);

   REQUIRE(str1 == "string two");
   REQUIRE(str2 == "string one");
}

TEST_CASE("QString16 truncate", "[qstring16]")
{
   QString16 str = "A wacky fox and sizeable pig jumped halfway over a blue moon";

   str.truncate(20);

   REQUIRE(str == "A wacky fox and size");
}

TEST_CASE("QString16 toLower", "[qstring16]")
{
   QString16 str = "Mango";

   SECTION ("toLower") {
      str = str.toLower();
      REQUIRE(str == "mango");
   }

   SECTION ("toUppper") {
      str = str.toUpper();
      REQUIRE(str == "MANGO");
   }

   SECTION ("toCaseFolded") {
      str = str.toCaseFolded();
      REQUIRE(str == "mango");
   }
}

TEST_CASE("QString16 to_integer", "[qstring16]")
{
   QString16 str = "FF";

   bool ok;

   {
      int value = str.toInteger<int>(&ok, 16);
      REQUIRE(ok == true);
      REQUIRE(value == 255);
   }

   {
      int value = str.toInteger<int>(&ok, 10);
      REQUIRE(ok == false);
      REQUIRE(value == 0);
   }

   {
      str = "-73";

      int value = str.toInteger<int>();
      REQUIRE(value == -73);
   }

   {
      str = "85";

      short value = str.toInteger<short>();
      REQUIRE(value == 85);
   }

   {
      str = "1234.56";

      double value = str.toDouble();
      REQUIRE(value == 1234.56);
   }

   {
      str = "1234.56";

      float value = str.toFloat();
      REQUIRE(value == 1234.56006f);
   }
}

TEST_CASE("QString16 toLower_german", "[qstring16]")
{
   QString16 str = QString16::fromUtf8( "HeizölrückstoßabdämpFung \u20A8 \u2122" );

   SECTION ("toLower") {
      str = str.toLower();

      REQUIRE(str == QString16("heizölrückstoßabdämpfung \u20A8 \u2122"));

      REQUIRE(str.length() == 28);
      REQUIRE(str[4].unicode()  == char32_t(246));
      REQUIRE(str[13].unicode() == char32_t(223));
   }

   SECTION ("toUppper") {
      str = str.toUpper();
      REQUIRE(str == QString16("HEIZÖLRÜCKSTOSSABDÄMPFUNG \u20A8 \u2122"));
   }

   SECTION ("toCaseFolded") {
      str = str.toCaseFolded();
      REQUIRE(str == QString16("heizölrückstossabdämpfung \u20A8 \u2122"));
   }
}

TEST_CASE("QString16 trimmed", "[qstring16]")
{
   QString16 str = "    A wacky fox and sizeable pig \n\t ";

   str = str.trimmed();

   REQUIRE(str == "A wacky fox and sizeable pig");
}
