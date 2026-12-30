# Typed multidimensional arrays, layout, slices, cast, quantization and explicit copies or
# device transfers. No color or model assumptions.
didpix_declare(tensor buf)

didpix_declare(tensor.layout buf)
didpix_library(tensor.layout
    PRIVATE buf
    HEADERS include/didpix/tensor/layout.hpp include/didpix/tensor/size.hpp
    SOURCES src/layout.cpp
    TESTS tests/layout.cpp
)

didpix_declare(tensor.view tensor.layout buf)
didpix_library(tensor.view
    PUBLIC tensor.layout
    PRIVATE buf
    HEADERS include/didpix/tensor/view.hpp
    SOURCES src/view.cpp
    TESTS tests/view.cpp
)

didpix_declare(tensor.slice tensor.layout buf)
didpix_library(tensor.slice
    PUBLIC tensor.layout
    PRIVATE buf
    HEADERS include/didpix/tensor/slice.hpp
    SOURCES src/slice.cpp
    TESTS tests/slice.cpp
)

didpix_declare(tensor.copy tensor.layout tensor.view)
didpix_library(tensor.copy
    PUBLIC tensor.layout tensor.view
    HEADERS include/didpix/tensor/copy.hpp
    SOURCES src/copy.cpp
    TESTS tests/copy.cpp
)

didpix_declare(tensor.cast tensor.layout tensor.view tensor.copy)
didpix_library(tensor.cast
    PUBLIC tensor.layout tensor.view
    PRIVATE tensor.copy
    HEADERS include/didpix/tensor/cast.hpp
    SOURCES src/cast.cpp src/cast_float.cpp
    TESTS tests/cast.cpp
)

didpix_declare(tensor.quant tensor.layout tensor.view tensor.cast buf)
didpix_library(tensor.quant
    PUBLIC tensor.layout tensor.view
    PRIVATE tensor.cast buf
    HEADERS include/didpix/tensor/quant.hpp include/didpix/tensor/encode.hpp
    SOURCES src/quant.cpp
    TESTS tests/quant.cpp
)

didpix_declare(tensor.device tensor.layout tensor.view tensor.copy buf)
didpix_library(tensor.device
    PUBLIC tensor.layout tensor.view
    PRIVATE tensor.copy buf
    HEADERS include/didpix/tensor/device.hpp
    SOURCES src/device.cpp
    TESTS tests/device.cpp
)

didpix_declare(tensor.compare tensor.layout tensor.view tensor.cast)
didpix_library(tensor.compare
    PUBLIC tensor.layout tensor.view
    PRIVATE tensor.cast
    HEADERS include/didpix/tensor/compare.hpp
    SOURCES src/compare.cpp
    TESTS tests/compare.cpp
)

if(DIDPIX_WITH_CUDA)
    didpix_declare(tensor.cuda tensor.device tensor.view tensor.layout tensor.slice)
    didpix_library(tensor.cuda
        BACKEND cmake/cuda.cmake
        PUBLIC tensor.device tensor.view tensor.layout
        PRIVATE tensor.slice
        HEADERS include/didpix/tensor/cuda.hpp
        SOURCES src/cuda.cpp
        TESTS tests/cuda.cpp
    )
endif()
