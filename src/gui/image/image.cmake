list(APPEND GUI_PUBLIC_INCLUDES
   QBitmap
   QIcon
   QIconEngine
   QIconEnginePlugin
   QIconSet
   QImage
   QImageIOHandler
   QImageIOHandlerFactoryInterface
   QImageIOPlugin
   QImageReader
   QImageWriter
   QMovie
   QPicture
   QPictureFormatInterface
   QPictureFormatPlugin
   QPictureIO
   QPixmap
   QPixmapCache
)

list(APPEND GUI_INCLUDES
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qbitmap.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qicon.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconengine.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconengineplugin.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconset.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimageiohandler.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimageiohandlerfactoryinterface.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimageioplugin.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimagereader.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimagewriter.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qmovie.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpicture.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpictureformatinterface.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpictureformatplugin.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpictureio.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmapcache.h
)

list(APPEND GUI_PRIVATE_INCLUDES
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qbmphandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qicohandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qicon_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconloader_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimagepixmapcleanuphooks_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qjpeghandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qnativeimage_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qgifhandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpaintengine_pic_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpicture_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap_blitter_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap_raster_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmapcache_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmapfilter_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpnghandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qppmhandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qtiffhandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qxbmhandler_p.h
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qxpmhandler_p.h
)

target_sources(CsGui
   PRIVATE
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qbmphandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qbitmap.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qicon.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconloader.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage_sse2.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage_ssse3.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimageiohandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimagereader.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimagewriter.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpaintengine_pic.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpicture.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpictureformatplugin.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmapcache.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmapfilter.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconengine.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qiconengineplugin.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qmovie.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap_raster.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap_blitter.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qnativeimage.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimagepixmapcleanuphooks.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qgifhandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qicohandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qpnghandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qjpeghandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qxpmhandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qxbmhandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qppmhandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qtiffhandler.cpp
   ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage_conversions.cpp

   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_aux.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_close.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_codec.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_color.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_compress.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_dir.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_dirinfo.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_dirread.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_dirwrite.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_dumpmode.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_error.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_extension.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_fax3.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_fax3sm.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_flush.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_getimage.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_hash_set.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_luv.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_lzw.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_next.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_open.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_packbits.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_pixarlog.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_predict.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_print.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_read.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_strip.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_swab.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_thunder.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_tile.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_version.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_warning.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_webp.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_write.c
   ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_zip.c
)

if (${JPEG_FOUND})
   # using system library

else()
   target_sources(CsGui
      PRIVATE
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jaricom.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcapimin.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcapistd-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcapistd-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcapistd-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcarith.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jccoefct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jccoefct-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jccolor-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jccolor-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jccolor-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcdctmgr-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcdctmgr-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcdiffct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcdiffct-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcdiffct-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jclossls-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jclossls-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jclossls-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jchuff.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcicc.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcinit.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jclhuff.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcmainct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcmainct-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcmainct-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcmarker.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcmaster.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcomapi.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcparam.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jcphuff.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcprepct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcprepct-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcprepct-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcsample-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcsample-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jcsample-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jctrans.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdapimin.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdapistd-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdapistd-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdapistd-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdarith.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdatadst.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdatasrc.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdcoefct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdcoefct-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdcolor-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdcolor-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdcolor-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jddctmgr-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jddctmgr-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jddiffct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jddiffct-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jddiffct-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdlossls-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdlossls-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdlossls-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdhuff.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdicc.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdinput.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdlhuff.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdmainct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdmainct-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdmainct-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdmarker.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdmaster.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdmerge-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdmerge-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdphuff.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdpostct-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdpostct-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdpostct-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdsample-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdsample-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jdsample-16.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jdtrans.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jerror.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jfdctflt.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jfdctfst-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jfdctfst-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jfdctint-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jfdctint-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctflt-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctflt-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctfst-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctfst-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctint-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctint-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctred-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jidctred-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jmemmgr.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jmemnobs.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/jpeg_nbits.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jquant1-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jquant1-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jquant2-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jquant2-12.c

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jutils-8.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jutils-12.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libjpeg/src/wrapper/jutils-16.c
   )
endif()

if (${PNG_FOUND})
   # using system library

   target_link_libraries(CsGui
      PUBLIC
      ${PNG_LIBRARIES}
   )

   target_include_directories(CsGui
      PRIVATE
      ${PNG_INCLUDE_DIR}
   )

else()
   target_sources(CsGui
      PRIVATE
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/png.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngerror.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngget.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngmem.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngpread.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngread.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngrio.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngrtran.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngrutil.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngset.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngtrans.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngwio.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngwrite.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngwtran.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/pngwutil.c
   )
endif()

if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm")
   target_sources(CsGui
      PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/image/qimage_neon.cpp

      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/arm/arm_init.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/arm/filter_neon.S
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/arm/filter_neon_intrinsics.c
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libpng/arm/palette_neon_intrinsics.c
   )
endif()

if(CMAKE_SYSTEM_NAME MATCHES "Windows")
   target_sources(CsGui
      PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/image/qpixmap_win.cpp
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_win32.c
   )

else()
   target_sources(CsGui
      PRIVATE
      ${CMAKE_SOURCE_DIR}/src/3rdparty/libtiff/libtiff/tif_unix.c
    )
endif()

