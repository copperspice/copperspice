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

#include <qimage.h>
#include <qimagereader.h>
#include <qimagewriter.h>

#include <qbuffer.h>
#include <qdir.h>
#include <qfile.h>
#include <qtemporarydir.h>

#include <cs_catch2.h>

using CsTiffMsgHandler = void (*)(const char *, const char *, va_list);

Q_GUI_EXPORT CsTiffMsgHandler cs_errorTiff(CsTiffMsgHandler bob);
Q_GUI_EXPORT CsTiffMsgHandler cs_warningTiff(CsTiffMsgHandler bob);

bool containsFormat(const QList<QString> &formats, const QString &format)
{
   for (const auto &item : formats) {
      if (item.toLower() == format.toLower()) {
         return true;
      }
   }

   return false;
}

// tiff
QImage createImageTiff(int width = 32, int height = 24)
{
   QImage image(width, height, QImage::Format_RGB32);

   image.fill(Qt::white);

   image.setPixel(0, 0, QColor(Qt::red).rgb());
   image.setPixel(1, 0, QColor(Qt::green).rgb());
   image.setPixel(2, 0, QColor(Qt::blue).rgb());

   return image;
}

bool writeTiff(const QString &fileName, const QImage &image)
{
   return image.save(fileName, "tif");
}

// jpeg, png
static QImage createTestImage()
{
   QImage image(16, 16, QImage::Format_RGB32);

   for (int y = 0; y < 16; ++y) {
      for (int x = 0; x < 16; ++x) {
         QRgb color = qRgb(10, 20, 30);

         if (x < 8 && y < 8) {
            color = qRgb(255, 0, 0);

         } else if (x >= 8 && y < 8) {
            color = qRgb(0, 255, 0);

         } else if (x < 8 && y >= 8) {
            color = qRgb(0, 0, 255);

         }

         image.setPixel(x, y, color);
      }
   }

   return image;
}

static bool samePixels(const QImage &a, const QImage &b)
{
   if (a.isNull() || b.isNull()) {
      return false;
   }

   if (a.size() != b.size()) {
      return false;
   }

   for (int y = 0; y < a.height(); ++y) {
      for (int x = 0; x < a.width(); ++x) {
         if (a.pixel(x, y) != b.pixel(x, y)) {
            return false;
         }
      }
   }

   return true;
}

// **
TEST_CASE("QImage traits", "[qimage]")
{
   REQUIRE(std::is_copy_constructible_v<QImage> == true);
   REQUIRE(std::is_move_constructible_v<QImage> == true);

   REQUIRE(std::is_copy_assignable_v<QImage> == true);
   REQUIRE(std::is_move_assignable_v<QImage> == true);

   REQUIRE(std::is_nothrow_move_constructible_v<QImage> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QImage> == false);

   REQUIRE(std::has_virtual_destructor_v<QImage> == true);
}

TEST_CASE("QImage constructor", "[qimage]")
{
   QImage image;

   REQUIRE(image.isNull() == true);
   REQUIRE(image.size()   == QSize(0, 0));
   REQUIRE(image.depth()  == 0);
   REQUIRE(image.width()  == 0);
   REQUIRE(image.height() == 0);
   REQUIRE(image.format() == QImage::Format_Invalid);

   //
   QImage solid(8, 6, QImage::Format_RGB32);

   REQUIRE(solid.isNull() == false);
   REQUIRE(solid.size()   == QSize(8, 6));
   REQUIRE(solid.depth()  == 32);
   REQUIRE(solid.width()  == 8);
   REQUIRE(solid.height() == 6);
   REQUIRE(solid.format() == QImage::Format_RGB32);

   //
   solid.setPixel(3, 2, qRgb(1, 2, 3));

   REQUIRE(solid.pixel(3, 2) == qRgb(1, 2, 3));

   //
   solid.fill(qRgb(9, 9, 9));

   REQUIRE(solid.pixel(0, 0) == qRgb(9, 9, 9));
   REQUIRE(solid.pixel(7, 5) == qRgb(9, 9, 9));
}

// **
TEST_CASE("JPEG format", "[qimage]")
{
   printf("Image format - Jpeg\n");

   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.jpg");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "jpg", 95) == true);

   //
   QImage loaded;

   REQUIRE(loaded.load(fileName) == true);
   REQUIRE(loaded.isNull() == false);
   REQUIRE(loaded.width()  == image.width());
   REQUIRE(loaded.height() == image.height());
   REQUIRE(loaded.size()   == image.size());

   //
   const QRgb expected = image.pixel(12, 12);
   const QRgb actual   = loaded.pixel(12, 12);

   REQUIRE(qAbs(qRed(expected)   - qRed(actual)) <= 16);
   REQUIRE(qAbs(qGreen(expected) - qGreen(actual)) <= 16);
   REQUIRE(qAbs(qBlue(expected)  - qBlue(actual)) <= 16);
}

// **
TEST_CASE("PNG format", "[qimage]")
{
   printf("Image format - Png\n");

   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.png");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "png") == true);

   //
   QImage loaded;

   REQUIRE(loaded.load(fileName) == true);
   REQUIRE(loaded.isNull() == false);
   REQUIRE(loaded.width()  == image.width());
   REQUIRE(loaded.height() == image.height());
   REQUIRE(loaded.size()   == image.size());
   REQUIRE(samePixels(image, loaded) == true);

   //
   const QImage fromFile(fileName);

   REQUIRE(fromFile.isNull() == false);
   REQUIRE(fromFile.size() == image.size());

   //
   const QString suffixPath = dirPath.filePath("suffix.png");

   REQUIRE(image.save(suffixPath) == true);

   //
   QImage suffixLoaded(suffixPath);

   REQUIRE(suffixLoaded.isNull() == false);
   REQUIRE(samePixels(image, suffixLoaded) == true);
}

TEST_CASE("PNG invalid", "[qimage]")
{
   {
      QImage image;

      REQUIRE(image.load("/no/such/dir/no-such-image.png") == false);
      REQUIRE(image.isNull() == true);

      const QImage fromFile("/no/such/dir/no-such-image.png");
      REQUIRE(fromFile.isNull() == true);
   }

   {
      QTemporaryDir tmpDir;
      REQUIRE(tmpDir.isValid() == true);

      QDir dirPath = QDir(tmpDir.path());
      const QString fileName = dirPath.filePath("garbage");

      //
      QFile file(fileName);

      REQUIRE(file.open(QIODevice::WriteOnly) == true);
      REQUIRE(file.write(QByteArray("Definitely not an image")) > 0);

      file.close();

      //
      QImage image;

      REQUIRE(image.load(fileName) == false);
      REQUIRE(image.isNull() == true);

      const QImage fromFile(fileName);
      REQUIRE(fromFile.isNull() == true);
   }

   {
      QImage image;

      REQUIRE(image.load(nullptr, "png") == false);
      REQUIRE(image.isNull() == true);
   }
}

TEST_CASE("PNG write-buffer", "[qimage]")
{
   const QImage image = createTestImage();

   QByteArray data;

   //
   QBuffer buffer_A(&data);

   REQUIRE(buffer_A.open(QIODevice::WriteOnly) == true);
   REQUIRE(image.save(&buffer_A, "png") == true);

   buffer_A.close();

   REQUIRE(data.isEmpty() == false);

   //
   QImage loaded;
   QBuffer buffer_B(&data);

   REQUIRE(buffer_B.open(QIODevice::ReadOnly) == true);
   REQUIRE(loaded.load(&buffer_B, "png") == true);
   REQUIRE(samePixels(image, loaded) == true);
}

// **
TEST_CASE("TIFF format", "[qimage]")
{
   printf("Image format - Tiff\n");

   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.tiff");

   //
   const QImage image = createImageTiff();

   REQUIRE(writeTiff(fileName, image) == true);

   //
   QImage decoded;

   REQUIRE(decoded.load(fileName) == true);
   REQUIRE(decoded.isNull() == false);

   REQUIRE(decoded.width()  == image.width());
   REQUIRE(decoded.height() == image.height());
   REQUIRE(decoded.size()   == image.size());

   REQUIRE(decoded.pixelColor(0, 0)   == QColor(Qt::red));
   REQUIRE(decoded.pixelColor(1, 0)   == QColor(Qt::green));
   REQUIRE(decoded.pixelColor(2, 0)   == QColor(Qt::blue));
   REQUIRE(decoded.pixelColor(10, 10) == QColor(Qt::white));
}

TEST_CASE("TIFF grayscale", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("gray.tiff");

   //
   QImage original(16, 16, QImage::Format_Grayscale8);

   for (int y = 0; y < original.height(); ++y) {
      for (int x = 0; x < original.width(); ++x) {
         int value = (x * 16 + y) % 256;
         original.setPixel(x, y, qRgb(value, value, value));
      }
   }

   REQUIRE(writeTiff(fileName, original) == true);

   //
   QImage decoded;

   REQUIRE(decoded.load(fileName) == true);
   REQUIRE(decoded.isNull() == false);

   REQUIRE(decoded.width()  == 16);
   REQUIRE(decoded.height() == 16);

   REQUIRE(decoded.pixelColor(0, 0).red()   == 0);
   REQUIRE(decoded.pixelColor(5, 5).red()   == 85);
   REQUIRE(decoded.pixelColor(15, 15).red() == 255);
}

TEST_CASE("TIFF invalid", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   QString fileName = dirPath.filePath("empty.tiff");

   // section A
   QFile file_A(fileName);

   REQUIRE(file_A.open(QIODevice::WriteOnly) == true);

   file_A.close();

   //
   QImage decoded_A;

   REQUIRE(decoded_A.load(fileName) == false);
   REQUIRE(decoded_A.isNull() == true);

   // section B
   fileName = dirPath.filePath("invalid.tiff");

   QFile file_B(fileName);

   REQUIRE(file_B.open(QIODevice::WriteOnly) == true);

   file_B.write("NOT_A_TIFF_FILE");
   file_B.close();

   //
   QImage decoded_B;

   REQUIRE(decoded_B.load(fileName) == false);
   REQUIRE(decoded_B.isNull() == true);

   // section C
   fileName = dirPath.filePath("random.tiff");

   QFile file_C(fileName);

   REQUIRE(file_C.open(QIODevice::WriteOnly) == true);

   //
   QByteArray data;

   for (int i = 0; i < 256; ++i) {
      data.append(char((i * 73 + 19) & 0xff));
   }

   REQUIRE(file_C.write(data) == data.size());

   file_C.close();

   //
   QImageReader reader_C(fileName);

   REQUIRE(reader_C.read().isNull() == true);
   REQUIRE(reader_C.format().toLower() == QString());
}

TEST_CASE("TIFF missing", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   QString fileName = dirPath.filePath("missing.tiff");

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == false);
   REQUIRE(reader.errorString().isEmpty() == false);
   REQUIRE(reader.format().toLower() == QString());

   //
   QImage decoded = reader.read();

   REQUIRE(decoded.isNull() == true);
}

TEST_CASE("TIFF read-write-A", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   QString fileName = dirPath.filePath("image.tiff");

   //
   QImage original = createImageTiff();

   REQUIRE(writeTiff(fileName, original) == true);

   //
   QFile source(fileName);
   REQUIRE(source.open(QIODevice::ReadOnly) == true);

   const QByteArray contents = source.readAll();
   source.close();

   //
   const QString alternateFile = dirPath.filePath("image.dat");

   QFile destination(alternateFile);
   REQUIRE(destination.open(QIODevice::WriteOnly) == true);

   REQUIRE(destination.write(contents) == contents.size());
   destination.close();

   // section A
   QImageReader reader_A(alternateFile);

   REQUIRE(reader_A.canRead()  == true);
   REQUIRE(reader_A.format().toLower() == "tiff");

   //
   QImage decoded_A = reader_A.read();

   REQUIRE(decoded_A.isNull() == false);
   REQUIRE(decoded_A.size() == original.size());

   // section B
   QImageReader reader_B(fileName, "tiff");

   REQUIRE(reader_B.canRead()  == true);
   REQUIRE(reader_B.format().toLower() == "tiff");

   //
   QImage decoded_B = reader_B.read();

   REQUIRE(decoded_B.isNull() == false);
}

TEST_CASE("TIFF read-write-B", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   QString fileName = dirPath.filePath("read-write.tiff");

   //
   QImage original(64, 48, QImage::Format_RGB32);

   for (int y = 0; y < original.height(); ++y) {
      for (int x = 0; x < original.width(); ++x) {
         const int red   = (x * 4) % 256;
         const int green = (y * 5) % 256;
         const int blue  = ((x + y) * 3) % 256;

         original.setPixel(x, y, qRgb(red, green, blue));
      }
   }

   //
   QImageWriter writer(fileName, "tiff");

   REQUIRE(writer.canWrite() == true);
   REQUIRE(writer.write(original) == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.format().toLower() == "tiff");

   //
   QImage decoded = reader.read();

   REQUIRE(decoded.isNull() == false);
   REQUIRE(decoded.size() == original.size());

   for (int y = 0; y < original.height(); ++y) {
      for (int x = 0; x < original.width(); ++x) {
         REQUIRE(decoded.pixel(x, y) == original.pixel(x, y));
      }
   }
}

TEST_CASE("TIFF signatures", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("signature.tiff");

   //
   QImage image = createImageTiff();

   REQUIRE(writeTiff(fileName, image) == true);

   //
   QFile file(fileName);

   REQUIRE(file.open(QIODevice::ReadOnly) == true);
   REQUIRE(file.size() > 4);

   //
   const QByteArray header = file.read(4);

   REQUIRE(header.size() == 4);

   //
   const QByteArray littleEndian("II\x2A\x00", 4);
   const QByteArray bigEndian("MM\x00\x2A", 4);

   const QByteArray bigTiffLittleEndian("II\x2B\x00", 4);
   const QByteArray bigTiffBigEndian("MM\x00\x2B", 4);

   //
   const bool validSignature = header == littleEndian || header == bigEndian ||
         header == bigTiffLittleEndian || header == bigTiffBigEndian;

   REQUIRE(validSignature == true);
}

TEST_CASE("TIFF truncated-file", "[qimage]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   QString fileName = dirPath.filePath("original.tiff");

   //
   QImage original = createImageTiff(128, 128);

   REQUIRE(writeTiff(fileName, original) == true);

   //
   QFile source(fileName);

   REQUIRE(source.open(QIODevice::ReadOnly) == true);

   //
   const QByteArray originalData = source.readAll();

   REQUIRE(originalData.size() > 16);

   source.close();

   // section A
   fileName = dirPath.filePath("short.tiff");

   QFile file_A(fileName);
   REQUIRE(file_A.open(QIODevice::WriteOnly) == true);

   file_A.write(originalData.left(2));
   file_A.close();

   // turn off tiff libraray messages
   auto handleErr  = cs_errorTiff(nullptr);
   auto handleWarn = cs_warningTiff(nullptr);

   //
   QImageReader reader_A(fileName);

   REQUIRE(reader_A.read().isNull() == true);
   REQUIRE(reader_A.format().toLower() == QString());

   // section B
   fileName = dirPath.filePath("truncated.tiff");

   QFile file_B(fileName);
   REQUIRE(file_B.open(QIODevice::WriteOnly) == true);

   file_B.write(originalData.left(8));
   file_B.close();

   //
   QImageReader reader_B(fileName);

   REQUIRE(reader_B.read().isNull() == true);
   REQUIRE(reader_B.format().toLower() == "tiff");

   // section C
   fileName = dirPath.filePath("partial.tiff");

   QFile file_C(fileName);
   REQUIRE(file_C.open(QIODevice::WriteOnly) == true);

   file_C.write(originalData.left(originalData.size() / 2));
   file_C.close();

   //
   QImageReader reader_C(fileName);

   //
   QImage decoded = reader_C.read();

   REQUIRE(decoded.isNull() == true);

   // restore tiff library messages
   cs_errorTiff(handleErr);
   cs_warningTiff(handleWarn);
}
