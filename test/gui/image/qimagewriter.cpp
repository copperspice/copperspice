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

#include <qimagewriter.h>
#include <qimage.h>
#include <qimageiohandler.h>
#include <qimagereader.h>

#include <qbuffer.h>
#include <qdir.h>
#include <qfile.h>
#include <qtemporarydir.h>

#include <cs_catch2.h>

static QImage createTestImage()
{
   QImage image(16, 16, QImage::Format_RGB32);

   for (int y = 0; y < 16; ++y) {
      for (int x = 0; x < 16; ++x) {
         QRgb color = qRgb(0, 0, 0);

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

static bool sameImage(const QImage &a, const QImage &b)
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

static bool startsWith(const QByteArray &data, const char *magic)
{
   if (data.size() < 4) {
      return false;
   }

   for (int i = 0; magic[i] != '\0'; ++i) {
      if (data.at(i) != magic[i]) {
         return false;
      }
   }

   return true;
}

// **
TEST_CASE("QImageWriter traits", "[qimagewriter]")
{
   REQUIRE(std::is_copy_constructible_v<QImageWriter> == false);
   REQUIRE(std::is_move_constructible_v<QImageWriter> == false);

   REQUIRE(std::is_copy_assignable_v<QImageWriter> == false);
   REQUIRE(std::is_move_assignable_v<QImageWriter> == false);

   REQUIRE(std::is_nothrow_move_constructible_v<QImageWriter> == false);
   REQUIRE(std::is_nothrow_move_assignable_v<QImageWriter> == false);

   REQUIRE(std::has_virtual_destructor_v<QImageWriter> == false);
}

TEST_CASE("QImageWriter errors", "[qimagewriter]")
{
   const QImage image = createTestImage();

   // section A
   QImageWriter writer_A;

   REQUIRE(writer_A.canWrite() == false);
   REQUIRE(writer_A.error() != QImageWriter::UnknownError);
   REQUIRE(writer_A.errorString().isEmpty() == false);
   REQUIRE(writer_A.write(image) == false);

   // section B
   QByteArray data_B;

   QBuffer buffer_B(&data_B);
   REQUIRE(buffer_B.open(QIODevice::WriteOnly) == true);

   //
   QImageWriter writer_B(&buffer_B, "xyz");

   REQUIRE(writer_B.canWrite() == false);
   REQUIRE(writer_B.error() == QImageWriter::UnsupportedFormatError);
   REQUIRE(writer_B.errorString().isEmpty() == false);
   REQUIRE(writer_B.write(image) == false);

   // section C
   QByteArray data_C;
   QBuffer buffer_C(&data_C);

   REQUIRE(buffer_C.open(QIODevice::WriteOnly) == true);

   //
   QImageWriter writer_C(&buffer_C, "png");

   REQUIRE(writer_C.canWrite() == true);
   REQUIRE(writer_C.error() == QImageWriter::UnknownError);
   REQUIRE(writer_C.errorString().isEmpty() == false);
}

TEST_CASE("QImageWriter property", "[qimagewriter]")
{
   QImageWriter writer;

   REQUIRE(writer.compression() == 0);
   REQUIRE(writer.device() == nullptr);
   REQUIRE(writer.fileName().isEmpty() == true);
   REQUIRE(writer.format().isEmpty() == true);
   REQUIRE(writer.gamma() == 0.0f);
   REQUIRE(writer.optimizedWrite() == false);
   REQUIRE(writer.progressiveScanWrite() == false);
   REQUIRE(writer.quality() == -1);
   REQUIRE(writer.subType().isEmpty() == true);
   REQUIRE(writer.transformation() == QImageIOHandler::TransformationNone);

   writer.setFormat("jpeg");
   REQUIRE(writer.format() == "jpeg");

   writer.setQuality(80);
   REQUIRE(writer.quality() == 80);

   writer.setCompression(9);
   REQUIRE(writer.compression() == 9);

   writer.setGamma(1.8f);
   REQUIRE(writer.gamma() == 1.8f);

   writer.setOptimizedWrite(true);
   REQUIRE(writer.optimizedWrite() == true);

   writer.setProgressiveScanWrite(true);
   REQUIRE(writer.progressiveScanWrite() == true);

   writer.setSubType(QByteArray("baseline"));
   REQUIRE(writer.subType() == QByteArray("baseline"));

   writer.setTransformation(QImageIOHandler::TransformationMirror);
   REQUIRE(writer.transformation() == QImageIOHandler::TransformationMirror);

   writer.setFileName("/tmp/ome-file.png");
   REQUIRE(writer.fileName() == "/tmp/ome-file.png");

   //
   QByteArray data = QByteArray("buffer");

   QBuffer buffer(&data);
   writer.setDevice(&buffer);

   REQUIRE(writer.device() == &buffer);
}

TEST_CASE("QImageWriter supported-types", "[qimagewriter]")
{
   const QStringList formats = QImageWriter::supportedImageFormats();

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
   REQUIRE(formats.contains("tiff") == true);
   REQUIRE(formats.contains("xbm")  == true);
   REQUIRE(formats.contains("xpm")  == true);

   //
   QStringList sorted(formats);
   std::sort(sorted.begin(), sorted.end());

   REQUIRE(formats == sorted);
}

TEST_CASE("QImageWriter write-bmp", "[qimagewriter]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.bmp");

   //
   const QImage image = createTestImage();

   //
   QImageWriter writer(fileName, "bmp");

   REQUIRE(writer.canWrite() == true);
   REQUIRE(writer.error() == QImageWriter::UnknownError);
   REQUIRE(writer.write(image) == true);

   //
   QFile file(fileName);

   REQUIRE(file.open(QIODevice::ReadOnly) == true);

   const QByteArray data = file.readAll();
   file.close();

   REQUIRE(data.isEmpty() == false);
   REQUIRE(startsWith(data, "BM") == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);
   REQUIRE(sameImage(image, reader.read()) == true);
}

TEST_CASE("QImageWriter write-buffer", "[qimagewriter]")
{
   const QImage image = createTestImage();

   QByteArray data;

   // section A
   QBuffer buffer_A(&data);

   REQUIRE(buffer_A.open(QIODevice::WriteOnly) == true);

   //
   QImageWriter writer(&buffer_A, "png");

   REQUIRE(writer.canWrite() == true);
   REQUIRE(writer.write(image) == true);

   buffer_A.close();

   //
   REQUIRE(data.isEmpty() == false);
   REQUIRE(startsWith(data, "\x89PNG") == true);

   // section B
   QBuffer buffer_B(&data);
   REQUIRE(buffer_B.open(QIODevice::ReadOnly) == true);

   //
   QImageReader reader(&buffer_B, "png");

   REQUIRE(reader.canRead() == true);
   REQUIRE(sameImage(image, reader.read()) == true);
}

TEST_CASE("QImageWriter write-jpeg", "[qimagewriter]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName_A = dirPath.filePath("test.jpg");

   // section A
   const QImage image = createTestImage();

   QImageWriter writer_A(fileName_A, "jpg");
   writer_A.setQuality(95);

   REQUIRE(writer_A.quality() == 95);
   REQUIRE(writer_A.write(image) == true);

   //
   QFile file_A(fileName_A);

   REQUIRE(file_A.open(QIODevice::ReadOnly) == true);

   const QByteArray data_A = file_A.readAll();
   file_A.close();

   REQUIRE(startsWith(data_A, "\xff\xd8\xff") == true);

   // section B
   const QString fileName_B = dirPath.filePath("low_compression.jpg");

   QImageWriter writer_B(fileName_B, "jpeg");
   writer_B.setQuality(10);

   REQUIRE(writer_B.write(image) == true);

   //
   QFile file_B(fileName_B);

   REQUIRE(file_B.open(QIODevice::ReadOnly) == true);

   const QByteArray data_B = file_B.readAll();
   file_B.close();

   REQUIRE(data_B.size() < data_A.size());

   //
   QImageReader reader_H(fileName_A);

   REQUIRE(reader_H.size() == image.size());

   //
   QImage result_H = reader_H.read();

   REQUIRE(result_H.isNull() == false);

   //
   QImageReader reader_L(fileName_B);
   QImage result_L = reader_L.read();

   REQUIRE(result_L.isNull() == false);
   REQUIRE(result_L.size() == image.size());
}

TEST_CASE("QImageWriter write-png", "[qimagewriter]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.png");

   //
   const QImage image = createTestImage();

   //
   QImageWriter writer(fileName, "png");

   REQUIRE(writer.canWrite() == true);
   REQUIRE(writer.error() == QImageWriter::UnknownError);
   REQUIRE(writer.write(image) == true);

   //
   QFile file(fileName);

   REQUIRE(file.open(QIODevice::ReadOnly) == true);

   const QByteArray data = file.readAll();
   file.close();

   REQUIRE(data.isEmpty() == false);
   REQUIRE(startsWith(data, "\x89PNG") == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);
   REQUIRE(reader.size() == image.size());
}

TEST_CASE("QImageWriter write-png-chunks", "[qimagewriter]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("text.png");

   //
   const QImage image = createTestImage();

   //
   QImageWriter writer(fileName, "png");
   writer.setText("Title", "Wrinkle In Time");

   REQUIRE(writer.write(image) == true);

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);

   //
   const QStringList keys = reader.textKeys();

   if (keys.contains("Title")) {
      REQUIRE(reader.text("Title") == "Wrinkle In Time");

   } else {
      REQUIRE(keys.isEmpty() == true);
   }
}

TEST_CASE("QImageWriter write-ppm", "[qimagewriter]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.ppm");

   //
   const QImage image = createTestImage();

   //
   QImageWriter writer(fileName, "ppm");

   REQUIRE(writer.canWrite() == true);
   REQUIRE(writer.error() == QImageWriter::UnknownError);
   REQUIRE(writer.write(image) == true);

   //
   QFile file(fileName);

   REQUIRE(file.open(QIODevice::ReadOnly) == true);

   const QByteArray data = file.readAll();
   file.close();

   REQUIRE(data.isEmpty() == false);
   REQUIRE((startsWith(data, "P6") == true || startsWith(data, "P3") == true));

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);
   REQUIRE(sameImage(image, reader.read()) == true);
}

TEST_CASE("QImageWriter write-tiff", "[qimagewriter]")
{
   QTemporaryDir tmpDir;
   REQUIRE(tmpDir.isValid() == true);

   QDir dirPath = QDir(tmpDir.path());
   const QString fileName = dirPath.filePath("test.tif");

   //
   const QImage image = createTestImage();

   //
   QImageWriter writer(fileName, "tif");

   REQUIRE(writer.canWrite() == true);
   REQUIRE(writer.error() == QImageWriter::UnknownError);
   REQUIRE(writer.write(image) == true);

   //
   QFile file(fileName);

   REQUIRE(file.open(QIODevice::ReadOnly) == true);

   const QByteArray data = file.readAll();
   file.close();

   REQUIRE(data.size() >= 4);
   REQUIRE((startsWith(data, "II\x2a\x00") == true || startsWith(data, "MM\x00\x2a") == true));

   //
   QImageReader reader(fileName);

   REQUIRE(reader.canRead() == true);
   REQUIRE(sameImage(image, reader.read()) == true);
}
