# In-memory pixels, color, resampling, filters, morphology, quality features, descriptors and
# tensor preparation. No file parsing or label policy.
didpix_declare(img buf tensor geo mask)

didpix_declare(img.view tensor.view tensor.layout buf)
didpix_library(img.view
    PUBLIC tensor.view tensor.layout
    PRIVATE buf
    HEADERS include/didpix/img/view.hpp
    SOURCES src/view.cpp
    TESTS tests/view.cpp
)

didpix_declare(img.prep img.view tensor.view buf tensor.cast tensor.quant)
didpix_library(img.prep
    PUBLIC img.view tensor.view tensor.quant
    PRIVATE buf tensor.cast
    HEADERS include/didpix/img/prep.hpp include/didpix/img/pack.hpp
    SOURCES src/prep.cpp
    TESTS tests/prep.cpp
)

didpix_declare(img.color img.view)
didpix_library(img.color
    PUBLIC img.view
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/color.hpp
    SOURCES src/color.cpp
    TESTS tests/color.cpp
)

didpix_declare(img.tone img.view)
didpix_library(img.tone
    PUBLIC img.view
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/tone.hpp
    SOURCES src/tone.cpp
    TESTS tests/tone.cpp
)

didpix_declare(img.warp img.view geo.maps)
didpix_library(img.warp
    PUBLIC img.view geo.maps
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/warp.hpp
    SOURCES src/warp.cpp
    TESTS tests/warp.cpp
)

didpix_declare(img.filter img.view buf)
didpix_library(img.filter
    PUBLIC img.view
    PRIVATE buf
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/filter.hpp
    SOURCES src/filter.cpp
    TESTS tests/filter.cpp
)

didpix_declare(img.edge img.view)
didpix_library(img.edge
    PUBLIC img.view
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/edge.hpp
    SOURCES src/edge.cpp
    TESTS tests/edge.cpp
)

didpix_declare(img.morph img.view)
didpix_library(img.morph
    PUBLIC img.view
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/morph.hpp
    SOURCES src/morph.cpp
    TESTS tests/morph.cpp
)

didpix_declare(img.hist img.view)
didpix_library(img.hist
    PUBLIC img.view
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/hist.hpp
    SOURCES src/hist.cpp
    TESTS tests/hist.cpp
)

didpix_declare(img.blend img.view mask.dense mask.runs buf)
didpix_library(img.blend
    PUBLIC img.view mask.dense mask.runs
    PRIVATE buf
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/blend.hpp
    SOURCES src/blend.cpp
    TESTS tests/blend.cpp
)

didpix_declare(img.quality img.view img.hist img.edge)
didpix_library(img.quality
    PUBLIC img.view
    PRIVATE img.hist img.edge
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/quality.hpp
    SOURCES src/quality.cpp
    TESTS tests/quality.cpp
)

didpix_declare(img.hash img.view img.warp)
didpix_library(img.hash
    PUBLIC img.view
    PRIVATE img.warp
    BACKEND cmake/opencv.cmake
    HEADERS include/didpix/img/hash.hpp
    SOURCES src/hash.cpp
    TESTS tests/hash.cpp
)
