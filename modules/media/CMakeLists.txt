# Encoded image, video, tensor and spatial streams to and from typed payloads. Tile access,
# seek, presentation times, EXIF and decoder capabilities. No dataset schema.
didpix_declare(media buf io tensor img scene)

didpix_declare(media.probe io.reader)
didpix_library(media.probe
    PUBLIC io.reader
    HEADERS include/didpix/media/probe.hpp
    SOURCES src/probe.cpp
    TESTS tests/probe.cpp
)

didpix_declare(media.meta media.probe io.reader)
didpix_library(media.meta
    PUBLIC media.probe io.reader
    HEADERS include/didpix/media/meta.hpp
    SOURCES src/meta.cpp
    TESTS tests/meta.cpp
)

didpix_declare(media.image media.probe io.reader img.view tensor.view)
didpix_library(media.image
    PUBLIC media.probe io.reader img.view tensor.view
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/image.hpp
    SOURCES src/image.cpp
    TESTS tests/image.cpp
)

didpix_declare(media.tiff media.probe io.reader img.view tensor.view)
didpix_library(media.tiff
    PUBLIC media.probe io.reader img.view tensor.view
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/tiff.hpp
    SOURCES src/tiff.cpp
    TESTS tests/tiff.cpp
)
