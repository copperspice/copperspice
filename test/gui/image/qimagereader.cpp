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

#include <qimagereader.h>
#include <qimage.h>
#include <qimageiohandler.h>
#include <qimagewriter.h>

#include <qbuffer.h>
#include <qcolor.h>
#include <qdir.h>
#include <qfile.h>
#include <qtemporarydir.h>

#include <cs_catch2.h>

static QImage createTestImage()
{
   QImage image(16, 16, QImage::Format_RGB32);

   for (int y = 0; y < 16; ++y) {
      for (int x = 0; x < 16; ++x) {
         QRgb color = qRgb(255, 255, 255);

         if (x < 8 && y < 8) {
            color = qRgb(255, 0, 0);

         } else if (x >= 8 && y < 8) {
            color = qRgb(0, 255, 0);

         } else if (x < 8 && y >= 8) {
            color = qRgb(0, 0, 255);

         } else {
            color = qRgb(0, 0, 0);
         }

         image.setPixel(x, y, color);
      }
   }

   return image;
}

static bool samePixels(const QImage &a, const QImage &b)
{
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
TEST_CASE("QImageReader traits", "[qimagereader]")
{
   REQUIRE(std::is_copy_constructible_v<QImageReader> == false);
   REQUIRE(std::is_move_constructible_v<QImageReader> == false);

   REQUIRE(std::is_copy_assignable_v<QImageReader> == false);
   REQUIRE(std::is_move_assignable_v<QImageReader> == false);

   REQUIRE(std::is_nothrow_move_constructible_v<QImageReader> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QImageReader> == false);

   REQUIRE(std::has_virtual_destructor_v<QImageReader> == false);
}

TEST_CASE("QImageReader autodetect", "[qimagereader]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("detect");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "png") == true);

   // section A
   QImageReader reader_A(fileName);

   REQUIRE(reader_A.autoDetectImageFormat() == true);
   REQUIRE(reader_A.error() == QImageReader::UnknownError);
   REQUIRE(reader_A.imageFormat() != QImage::Format_Invalid);
   REQUIRE(reader_A.canRead() == true);
   REQUIRE(reader_A.size() == image.size());

   // section B
   QImageReader reader_B(fileName);

   reader_B.setAutoDetectImageFormat(false);

   REQUIRE(reader_B.autoDetectImageFormat() == false);
   REQUIRE(reader_A.error() == QImageReader::UnknownError);
   REQUIRE(reader_B.canRead() == false);
}

TEST_CASE("QImageReader errors", "[qimagereader]")
{
   // section A
   QImageReader reader_A("/no/such/dir/no-such-image.png");

   REQUIRE(reader_A.canRead() == false);
   REQUIRE(reader_A.device()  != nullptr);
   REQUIRE(reader_A.error()   == QImageReader::FileNotFoundError);
   REQUIRE(reader_A.errorString().isEmpty() == false);
   REQUIRE(reader_A.read().isNull() == true);

   // section B
   QByteArray data_B = QByteArray("This is definitely not an image");

   QBuffer buffer_B(&data_B);
   REQUIRE(buffer_B.open(QIODevice::ReadOnly) == true);

   buffer_B.close();

   //
   QImageReader reader_B(&buffer_B, "png");

   REQUIRE(reader_B.canRead() == false);
   REQUIRE(reader_B.device()  != nullptr);
   REQUIRE(reader_B.error()   == QImageReader::UnsupportedFormatError);
   REQUIRE(reader_B.errorString().isEmpty() == false);
   REQUIRE(reader_B.read().isNull() == true);

   // section C
   QImageReader reader_C(nullptr, "png");

   REQUIRE(reader_C.canRead() == false);
   REQUIRE(reader_C.device()  == nullptr);
   REQUIRE(reader_C.error()   == QImageReader::DeviceError);
   REQUIRE(reader_C.errorString().isEmpty() == false);
   REQUIRE(reader_C.read().isNull() == true);

   // section D
   QByteArray data_D = QByteArray("anywho");

   QBuffer buffer_D(&data_D);
   REQUIRE(buffer_D.open(QIODevice::ReadOnly) == true);

   buffer_D.close();

   //
   QImageReader reader_D(&buffer_D, "xyz");

   REQUIRE(reader_D.canRead() == false);
   REQUIRE(reader_D.device()  != nullptr);
   REQUIRE(reader_D.error()   == QImageReader::UnsupportedFormatError);
   REQUIRE(reader_D.errorString().isEmpty() == false);
   REQUIRE(reader_D.read().isNull() == true);

   // section E
   const QImage image = createTestImage();

   QByteArray pngData;

   QBuffer buffer_E(&pngData);

   REQUIRE(buffer_E.open(QIODevice::WriteOnly) == true);
   REQUIRE(image.save(&buffer_E, "png") == true);

   buffer_E.close();

   // section F
   QBuffer buffer_F(&pngData);
   REQUIRE(buffer_F.open(QIODevice::ReadOnly) == true);

   QImageReader reader_F(&buffer_F, "png");

   REQUIRE(reader_F.read().isNull() == false);
   REQUIRE(reader_F.read().isNull() == true);
}

TEST_CASE("QImageReader property", "[qimagereader]")
{
   QImageReader reader;

   REQUIRE(reader.autoDetectImageFormat() == true);
   REQUIRE(reader.autoTransform() == false);
   REQUIRE(reader.clipRect() == QRect());
   REQUIRE(reader.decideFormatFromContent() == false);
   REQUIRE(reader.device() == nullptr);
   REQUIRE(reader.fileName().isEmpty() == true);
   REQUIRE(reader.format().isEmpty() == true);
   REQUIRE(reader.quality() == -1);
   REQUIRE(reader.scaledClipRect() == QRect());
   REQUIRE(reader.scaledSize() == QSize());
   REQUIRE(reader.subType().isEmpty() == true);
   REQUIRE(reader.transformation() == QImageIOHandler::TransformationNone);

   reader.setFormat("jpeg");
   REQUIRE(reader.format() == "jpeg");

   reader.setAutoDetectImageFormat(false);
   REQUIRE(reader.autoDetectImageFormat() == false);

   reader.setDecideFormatFromContent(false);
   REQUIRE(reader.decideFormatFromContent() == false);

   reader.setAutoTransform(false);
   REQUIRE(reader.autoTransform() == false);

   reader.setQuality(75);
   REQUIRE(reader.quality() == 75);

   reader.setClipRect(QRect(1, 2, 3, 4));
   REQUIRE(reader.clipRect() == QRect(1, 2, 3, 4));

   reader.setScaledSize(QSize(32, 24));
   REQUIRE(reader.scaledSize() == QSize(32, 24));

   reader.setScaledClipRect(QRect(0, 0, 8, 8));
   REQUIRE(reader.scaledClipRect() == QRect(0, 0, 8, 8));

   reader.setGamma(2.2f);
   REQUIRE(reader.gamma() == 0.0f);

   //
   const QColor backgroundBefore = reader.backgroundColor();
   reader.setBackgroundColor(QColor(Qt::red));
   REQUIRE(reader.backgroundColor() == backgroundBefore);

   reader.setFileName("/tmp/some-file.png");
   REQUIRE(reader.fileName() == "/tmp/some-file.png");

   //
   QByteArray data = QByteArray("buffer");

   QBuffer buffer(&data);
   reader.setDevice(&buffer);

   REQUIRE(reader.device() == &buffer);
}

TEST_CASE("QImageReader read-bmp", "[qimagereader]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.bmp");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "bmp") == true);

   //
   QImageReader bmpReader(fileName);

   REQUIRE(bmpReader.canRead() == true);
   REQUIRE(samePixels(image, bmpReader.read()) == true);
}

TEST_CASE("QImageReader read-jpeg", "[qimagereader]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.jpg");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "jpg", 95) == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);
   REQUIRE(reader.size() == image.size());

   //
   const QImage result = reader.read();

   REQUIRE(result.isNull() == false);
   REQUIRE(result.size() == image.size());

   //
   const QRgb expected = image.pixel(12, 12);
   const QRgb actual   = result.pixel(12, 12);

   REQUIRE(qAbs(qRed(expected)   - qRed(actual)) <= 16);
   REQUIRE(qAbs(qGreen(expected) - qGreen(actual)) <= 16);
   REQUIRE(qAbs(qBlue(expected)  - qBlue(actual)) <= 16);
}

TEST_CASE("QImageReader read-png", "[qimagereader]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.png");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "png") == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);

   REQUIRE(reader.error() == QImageReader::UnknownError);
   REQUIRE(reader.imageFormat() != QImage::Format_Invalid);
   REQUIRE(reader.size() == image.size());

   //
   const QImage result = reader.read();

   REQUIRE(result.isNull() == false);
   REQUIRE(result.size() == image.size());

   REQUIRE(samePixels(image, result) == true);

   REQUIRE(reader.fileName() == fileName);
   REQUIRE(reader.jumpToImage(1) == false);
   REQUIRE(reader.jumpToNextImage() == false);
   REQUIRE(reader.supportsAnimation() == false);

   //
   const QStringList keys = reader.textKeys();

   REQUIRE(keys.size() <= 1);

   if (keys.size() == 1) {
      REQUIRE(keys.first().isEmpty() == true);
   }

   REQUIRE(reader.text("Author").isEmpty() == true);
}

TEST_CASE("QImageReader read-ppm", "[qimagereader]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.ppm");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "ppm") == true);

   //
   QImageReader ppmReader(fileName);

   REQUIRE(ppmReader.canRead() == true);
   REQUIRE(samePixels(image, ppmReader.read()) == true);
}

TEST_CASE("QImageReader read-tiff", "[qimagereader]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.tif");

   //
   const QImage image = createTestImage();

   REQUIRE(image.save(fileName, "tif") == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);
   REQUIRE(reader.size() == image.size());

   //
   const QImage result = reader.read();

   REQUIRE(result.isNull() == false);
   REQUIRE(samePixels(image, result) == true);
}

TEST_CASE("QImageReader supported-types", "[qimagereader]")
{
   const QStringList formats = QImageReader::supportedImageFormats();

   REQUIRE(formats.contains("bmp")  == true);
   REQUIRE(formats.contains("gif")  == true);
   REQUIRE(formats.contains("ico")  == true);
   REQUIRE(formats.contains("jpeg") == true);
   REQUIRE(formats.contains("jpg")  == true);
   REQUIRE(formats.contains("pbm")  == true);
   REQUIRE(formats.contains("pgm")  == true);
   REQUIRE(formats.contains("png")  == true);
   REQUIRE(formats.contains("ppm")  == true);
   REQUIRE(formats.contains("tif")  == true);
   REQUIRE(formats.contains("xbm")  == true);
   REQUIRE(formats.contains("xpm")  == true);

   //
   QStringList sorted(formats);
   std::sort(sorted.begin(), sorted.end());

   REQUIRE(formats == sorted);

   //
   const QStringList mimeTypes = QImageReader::supportedMimeTypes();

   REQUIRE(mimeTypes.contains("image/gif")  == true);
   REQUIRE(mimeTypes.contains("image/jpeg") == true);
   REQUIRE(mimeTypes.contains("image/png")  == true);
   REQUIRE(mimeTypes.contains("image/tiff") == true);

   QStringList sortedMime(mimeTypes);
   std::sort(sortedMime.begin(), sortedMime.end());

   REQUIRE(mimeTypes == sortedMime);
}
