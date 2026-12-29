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
