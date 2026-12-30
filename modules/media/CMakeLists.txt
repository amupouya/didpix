# Encoded image, video, tensor and spatial streams to and from typed payloads. Tile access,
# seek, presentation times, EXIF and decoder capabilities. No dataset schema.
didpix_declare(media buf io tensor img scene)

didpix_declare(media.probe io.reader)
didpix_library(media.probe
    PUBLIC io.reader
    HEADERS include/didpix/media/probe.hpp include/didpix/media/encoded.hpp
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

didpix_declare(media.image media.probe io.reader img.view tensor.view tensor.layout)
didpix_library(media.image
    PUBLIC media.probe io.reader img.view tensor.view
    PRIVATE tensor.layout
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

didpix_declare(media.array media.probe io.reader tensor.view tensor.copy tensor.layout)
didpix_library(media.array
    PUBLIC media.probe io.reader tensor.view
    PRIVATE tensor.copy tensor.layout
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/array.hpp
    SOURCES src/array.cpp src/array_zip.cpp src/array.hpp
    TESTS tests/array.cpp
)

didpix_declare(media.time media.probe scene.clock)
didpix_library(media.time
    PUBLIC media.probe scene.clock
    HEADERS include/didpix/media/time.hpp
    SOURCES src/time.cpp
    TESTS tests/time.cpp
)

didpix_declare(media.seq media.image media.time media.probe io.reader)
didpix_library(media.seq
    PUBLIC media.image media.time media.probe io.reader
    HEADERS include/didpix/media/seq.hpp
    SOURCES src/seq.cpp
    TESTS tests/seq.cpp
)

didpix_declare(media.video media.time media.probe io.reader img.view tensor.view scene.clock)
didpix_library(media.video
    PUBLIC media.time media.probe io.reader img.view tensor.view scene.clock
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/video.hpp
    SOURCES src/video.cpp src/video_write.cpp
    TESTS tests/video.cpp
)

didpix_declare(media.live media.video media.probe)
didpix_library(media.live
    PUBLIC media.video media.probe
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/live.hpp
    SOURCES src/live.cpp
    TESTS tests/live.cpp
)

didpix_declare(media.cloud media.probe io.reader scene.attr tensor.view tensor.cast)
didpix_library(media.cloud
    PUBLIC media.probe io.reader scene.attr tensor.view
    PRIVATE tensor.cast
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/cloud.hpp
    SOURCES src/cloud.cpp src/cloud_las.cpp src/cloud.hpp
    TESTS tests/cloud.cpp
)

didpix_declare(media.mesh media.probe io.reader scene.mesh)
didpix_library(media.mesh
    PUBLIC media.probe io.reader scene.mesh
    BACKEND cmake/codecs.cmake
    HEADERS include/didpix/media/mesh.hpp
    SOURCES src/mesh.cpp
    TESTS tests/mesh.cpp
)

didpix_declare(media.depth media.probe io.reader scene.depth tensor.view media.array media.image media.tiff)
didpix_library(media.depth
    PUBLIC media.probe io.reader scene.depth tensor.view
    PRIVATE media.array media.image media.tiff
    HEADERS include/didpix/media/depth.hpp
    SOURCES src/depth.cpp
    TESTS tests/depth.cpp
)

didpix_declare(media.volume media.probe io.reader scene.volume tensor.view media.array)
didpix_library(media.volume
    PUBLIC media.probe io.reader scene.volume tensor.view
    PRIVATE media.array
    HEADERS include/didpix/media/volume.hpp
    SOURCES src/volume.cpp
    TESTS tests/volume.cpp
)
